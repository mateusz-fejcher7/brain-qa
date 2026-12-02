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
        if (client.busy || partBox.currentValue === undefined)
            return
        client.ask(partBox.currentValue, questionField.text)
        if (client.busy)
            questionField.clear() // ready for a follow-up question
    }

    // No scrolling while the answer streams in; jump to the bottom once it is complete.
    Connections {
        target: client
        function onBusyChanged() {
            if (!client.busy)
                root.scrollConversationToEnd()
        }
    }

    function scrollConversationToEnd() {
        // Deferred, so the final text has been laid out before we scroll.
        Qt.callLater(function() {
            const flick = replyScroll.contentItem as Flickable
            if (flick)
                flick.contentY = Math.max(0, flick.contentHeight - flick.height)
        })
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
            enabled: !client.busy
            onActivated: client.clearChat() // a new part starts a new chat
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
            Layout.fillWidth: true
            spacing: 8

            Label {
                text: qsTr("Conversation")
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

            Item { Layout.fillWidth: true }

            Button {
                text: qsTr("New chat")
                enabled: !client.busy && client.transcript.length > 0
                onClicked: client.clearChat()
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: root.palette.base
            border.color: root.palette.mid
            radius: 4

            ScrollView {
                id: replyScroll
                anchors.fill: parent
                anchors.margins: 1 // keep the border visible
                // Without this, the content is as wide as the longest unwrapped line,
                // which allows sideways scrolling into empty space. Text wraps, so only scroll vertically.
                contentWidth: availableWidth

                // A plain TextEdit, not a TextArea: inside a ScrollView a TextArea scrolls to keep
                // its cursor visible, so every streamed chunk made the view jump. TextEdit leaves
                // the scroll position alone, so the user can scroll freely while the AI writes.
                TextEdit {
                    id: replyArea
                    width: replyScroll.availableWidth
                    padding: 8
                    readOnly: true
                    selectByMouse: true
                    wrapMode: TextEdit.Wrap
                    text: client.transcript
                    color: root.palette.text
                    selectionColor: root.palette.highlight
                    selectedTextColor: root.palette.highlightedText
                }
            }

            Label {
                anchors.fill: parent
                anchors.margins: 9
                visible: replyArea.length === 0
                text: qsTr("The answer will appear here. You can ask follow-up questions about the same part.")
                wrapMode: Text.Wrap
                opacity: 0.5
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
