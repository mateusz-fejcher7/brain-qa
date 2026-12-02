#pragma once

#include <QByteArray>
#include <QJsonArray>
#include <QNetworkAccessManager>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

class QNetworkReply;

// Talks to a local Ollama server and answers questions about one brain part,
// using the matching file from the ai-data folder as the only knowledge source.
// Keeps a short chat history per part, so follow-up questions work.
class OllamaClient : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString reply READ reply NOTIFY replyChanged FINAL)
    Q_PROPERTY(QString transcript READ transcript NOTIFY transcriptChanged FINAL)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged FINAL)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged FINAL)
    Q_PROPERTY(QVariantList parts READ parts CONSTANT FINAL)
    Q_PROPERTY(QString model READ model WRITE setModel NOTIFY modelChanged FINAL)

public:
    explicit OllamaClient(QObject *parent = nullptr);

    QString reply() const { return m_reply; }
    QString transcript() const;
    QString error() const { return m_error; }
    bool busy() const { return m_busy; }
    QVariantList parts() const { return m_parts; }
    QString model() const { return m_model; }
    void setModel(const QString &model);

    // partId is the file name without ".md", e.g. "hippocampus".
    // Asking about a different part than before starts a new chat.
    Q_INVOKABLE void ask(const QString &partId, const QString &question);
    Q_INVOKABLE void cancel();
    Q_INVOKABLE void clearChat();

signals:
    void replyChanged();
    void transcriptChanged();
    void errorChanged();
    void busyChanged();
    void modelChanged();

private:
    void loadParts();
    QString readFile(const QString &path) const;
    void handleLine(const QByteArray &line);
    void onReadyRead();
    void onFinished();
    void setError(const QString &error);
    void setBusy(bool busy);

    QNetworkAccessManager m_manager;
    QPointer<QNetworkReply> m_networkReply;
    QByteArray m_buffer;
    QJsonArray m_history;      // earlier user/assistant messages for m_historyPartId
    QString m_historyPartId;
    QString m_pendingQuestion; // question of the request in flight
    QVariantList m_parts;
    QString m_dataDir;
    QString m_model;
    QString m_endpoint;
    QString m_reply;
    QString m_error;
    bool m_busy = false;
};
