#include "OllamaClient.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <algorithm>

namespace {
constexpr auto kDefaultModel = "llama3.2:1b";
constexpr auto kDefaultEndpoint = "http://localhost:11434/api/chat";
constexpr double kTemperature = 0.3;
// System prompt (~1.4-1.7k tokens) + up to kMaxHistoryTurns earlier exchanges + the new answer.
constexpr int kContextTokens = 8192;
constexpr int kMaxHistoryTurns = 6; // one turn = one question + one answer
constexpr int kInactivityTimeoutMs = 120000; // first request may load the model
} // namespace

OllamaClient::OllamaClient(QObject *parent)
    : QObject(parent)
    , m_model(QString::fromLatin1(kDefaultModel))
    , m_endpoint(QString::fromLatin1(kDefaultEndpoint))
{
    const QString envDir = qEnvironmentVariable("BRAIN_AI_DATA");
    m_dataDir = envDir.isEmpty() ? QStringLiteral(AI_DATA_DIR) : envDir;

    const QString envModel = qEnvironmentVariable("BRAIN_AI_MODEL");
    if (!envModel.isEmpty())
        m_model = envModel;

    loadParts();
}

void OllamaClient::setModel(const QString &model)
{
    if (m_model == model)
        return;
    m_model = model;
    emit modelChanged();
}

QString OllamaClient::readFile(const QString &path) const
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};
    return QString::fromUtf8(file.readAll());
}

void OllamaClient::loadParts()
{
    // Every top-level *.md file in ai-data is one brain part.
    // The display name is the first "# Title" line of the file.
    struct Part { QString id; QString name; };
    QList<Part> found;

    const QFileInfoList files = QDir(m_dataDir).entryInfoList({ QStringLiteral("*.md") }, QDir::Files);
    for (const QFileInfo &info : files) {
        const QString text = readFile(info.absoluteFilePath());
        QString name = info.completeBaseName();
        if (text.startsWith(QLatin1String("# "))) {
            const QString title = text.section(QLatin1Char('\n'), 0, 0).mid(2).trimmed();
            if (!title.isEmpty())
                name = title;
        }
        found.append({ info.completeBaseName(), name });
    }

    std::sort(found.begin(), found.end(), [](const Part &a, const Part &b) {
        return a.name.localeAwareCompare(b.name) < 0;
    });

    for (const Part &part : std::as_const(found))
        m_parts.append(QVariantMap{ { QStringLiteral("id"), part.id },
                                    { QStringLiteral("name"), part.name } });

    if (m_parts.isEmpty())
        setError(tr("No part files found in %1").arg(m_dataDir));
}

void OllamaClient::ask(const QString &partId, const QString &question)
{
    if (m_busy)
        return;

    const QString trimmed = question.trimmed();
    if (trimmed.isEmpty()) {
        setError(tr("Type a question first."));
        return;
    }

    // The system prompt holds the part's data, so a different part means a new chat.
    if (partId != m_historyPartId) {
        m_history = QJsonArray();
        m_historyPartId = partId;
    }

    const QString rules = readFile(m_dataDir + QStringLiteral("/context/01-assistant-rules.md"));
    const QString partData = readFile(m_dataDir + QLatin1Char('/') + partId + QStringLiteral(".md"));
    if (partData.isEmpty()) {
        setError(tr("No data file found for part \"%1\" in %2").arg(partId, m_dataDir));
        return;
    }

    const QString system = rules
        + QStringLiteral("\n\n### PART DATA\n") + partData;

    // system prompt, then the earlier exchanges, then the new question
    QJsonArray messages{ QJsonObject{ { QStringLiteral("role"), QStringLiteral("system") },
                                      { QStringLiteral("content"), system } } };
    for (const QJsonValue &message : std::as_const(m_history))
        messages.append(message);
    messages.append(QJsonObject{ { QStringLiteral("role"), QStringLiteral("user") },
                                 { QStringLiteral("content"), trimmed } });

    const QJsonObject body{
        { QStringLiteral("model"), m_model },
        { QStringLiteral("stream"), true },
        { QStringLiteral("options"), QJsonObject{ { QStringLiteral("temperature"), kTemperature },
                                                  { QStringLiteral("num_ctx"), kContextTokens } } },
        { QStringLiteral("messages"), messages },
    };

    QNetworkRequest request{ QUrl(m_endpoint) };
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setTransferTimeout(kInactivityTimeoutMs);

    m_pendingQuestion = trimmed;
    m_reply.clear();
    emit replyChanged();
    emit transcriptChanged();
    setError({});
    m_buffer.clear();
    setBusy(true);

    m_networkReply = m_manager.post(request, QJsonDocument(body).toJson(QJsonDocument::Compact));
    connect(m_networkReply, &QNetworkReply::readyRead, this, &OllamaClient::onReadyRead);
    connect(m_networkReply, &QNetworkReply::finished, this, &OllamaClient::onFinished);
}

void OllamaClient::cancel()
{
    if (m_networkReply)
        m_networkReply->abort();
}

void OllamaClient::clearChat()
{
    if (m_busy)
        return;
    m_history = QJsonArray();
    m_historyPartId.clear();
    m_reply.clear();
    emit replyChanged();
    emit transcriptChanged();
    setError({});
}

QString OllamaClient::transcript() const
{
    const QString you = tr("You: ");
    const QString ai = tr("AI: ");

    QString text;
    for (const QJsonValue &value : m_history) {
        const QJsonObject message = value.toObject();
        const bool isUser = message.value(QStringLiteral("role")).toString() == QLatin1String("user");
        text += (isUser ? you : ai) + message.value(QStringLiteral("content")).toString()
            + QStringLiteral("\n\n");
    }
    if (!m_pendingQuestion.isEmpty())
        text += you + m_pendingQuestion + QStringLiteral("\n\n") + ai + m_reply;
    return text.trimmed();
}

void OllamaClient::handleLine(const QByteArray &line)
{
    if (line.trimmed().isEmpty())
        return;

    const QJsonObject obj = QJsonDocument::fromJson(line).object();
    if (obj.contains(QStringLiteral("error"))) {
        setError(obj.value(QStringLiteral("error")).toString());
        return;
    }

    const QString chunk = obj.value(QStringLiteral("message")).toObject()
                              .value(QStringLiteral("content")).toString();
    if (!chunk.isEmpty()) {
        m_reply += chunk;
        emit replyChanged();
        emit transcriptChanged();
    }
}

void OllamaClient::onReadyRead()
{
    if (!m_networkReply)
        return;

    // Ollama streams one JSON object per line (NDJSON).
    m_buffer += m_networkReply->readAll();
    qsizetype newline;
    while ((newline = m_buffer.indexOf('\n')) >= 0) {
        handleLine(m_buffer.left(newline));
        m_buffer.remove(0, newline + 1);
    }
}

void OllamaClient::onFinished()
{
    QNetworkReply *reply = m_networkReply;
    if (!reply)
        return;

    onReadyRead();
    handleLine(m_buffer);
    m_buffer.clear();

    const QNetworkReply::NetworkError netError = reply->error();
    if (netError != QNetworkReply::NoError
        && netError != QNetworkReply::OperationCanceledError
        && m_error.isEmpty()) {
        if (netError == QNetworkReply::ConnectionRefusedError
            || netError == QNetworkReply::HostNotFoundError) {
            setError(tr("Cannot reach Ollama at %1. Start the Ollama app (or run \"ollama serve\") and try again.")
                         .arg(m_endpoint));
        } else {
            setError(reply->errorString());
        }
    }

    // Keep the exchange for follow-up questions (also a stopped, partial answer).
    // Failed requests are dropped, so the user can simply ask again.
    if (m_error.isEmpty() && !m_reply.isEmpty()) {
        m_history.append(QJsonObject{ { QStringLiteral("role"), QStringLiteral("user") },
                                      { QStringLiteral("content"), m_pendingQuestion } });
        m_history.append(QJsonObject{ { QStringLiteral("role"), QStringLiteral("assistant") },
                                      { QStringLiteral("content"), m_reply } });
        while (m_history.size() > kMaxHistoryTurns * 2) {
            m_history.removeFirst();
            m_history.removeFirst();
        }
    }
    m_pendingQuestion.clear();
    emit transcriptChanged();

    reply->deleteLater();
    m_networkReply = nullptr;
    setBusy(false);
}

void OllamaClient::setError(const QString &error)
{
    if (m_error == error)
        return;
    m_error = error;
    emit errorChanged();
}

void OllamaClient::setBusy(bool busy)
{
    if (m_busy == busy)
        return;
    m_busy = busy;
    emit busyChanged();
}
