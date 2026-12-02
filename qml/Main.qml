import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import BrainQA

ApplicationWindow {
    id: root

    width: 720
    height: 640
    visible: true
    title: qsTr("Brain Q&A")

    OllamaClient {
        id: client
    }

    function ask() {
        if (!client.busy && partBox.currentValue !== undefined)
            client.ask(partBox.currentValue, questionField.text)
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        Label {
            text: qsTr("Brain part")
            font.bold: true
        }

        ComboBox {
            id: partBox
            Layout.fillWidth: true
            model: client.parts
            textRole: "name"
            valueRole: "id"
        }

        Label {
            text: qsTr("Your question")
            font.bold: true
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TextField {
                id: questionField
                Layout.fillWidth: true
                placeholderText: qsTr("e.g. What does it do? Where is it located?")
                enabled: !client.busy
                onAccepted: root.ask()
            }

            Button {
                text: client.busy ? qsTr("Stop") : qsTr("Ask")
                enabled: client.busy || (questionField.text.trim().length > 0 && partBox.count > 0)
                onClicked: client.busy ? client.cancel() : root.ask()
            }
        }

        RowLayout {
            spacing: 8

            Label {
                text: qsTr("Answer")
                font.bold: true
            }

            BusyIndicator {
                running: client.busy
                visible: client.busy
                implicitWidth: 20
                implicitHeight: 20
            }

            Label {
                text: qsTr("model: %1").arg(client.model)
                opacity: 0.6
                font.pixelSize: 11
            }
        }

        ScrollView {
            id: replyScroll
            Layout.fillWidth: true
            Layout.fillHeight: true

            TextArea {
                id: replyArea
                readOnly: true
                wrapMode: TextArea.Wrap
                text: client.reply
                placeholderText: client.busy ? qsTr("Thinking...") : qsTr("The answer will appear here.")
                background: Rectangle {
                    color: palette.base
                    border.color: palette.mid
                    radius: 4
                }
                onTextChanged: replyScroll.ScrollBar.vertical.position =
                               1.0 - replyScroll.ScrollBar.vertical.size
            }
        }

        Label {
            Layout.fillWidth: true
            visible: client.error.length > 0
            text: client.error
            color: "#c0392b"
            wrapMode: Text.Wrap
        }
    }
}
