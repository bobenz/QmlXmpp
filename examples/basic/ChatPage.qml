import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QmlXmpp

Page {
    id: chatPage
    title: jid

    required property string jid
    signal back()

    // Get conversation model for this JID
    property var conversation: XmppClient.messages.getConversation(jid)

    header: ToolBar {
        RowLayout {
            anchors.fill: parent

            ToolButton {
                icon.name: "go-previous"
                text: qsTr("<")
                onClicked: chatPage.back()
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0

                Label {
                    text: chatPage.jid
                    font.bold: true
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }

                Label {
                    id: typingIndicator
                    text: qsTr("typing...")
                    font.pixelSize: 11
                    color: "gray"
                    visible: false
                }
            }

            // Call button (if calls are enabled)
            ToolButton {
                icon.name: "call-start"
                text: qsTr("Call")
                visible: typeof XmppClient.calls !== "undefined"
                onClicked: XmppClient.calls.call(chatPage.jid, false)
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Message list
        ListView {
            id: messageList
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: chatPage.conversation
            clip: true
            spacing: 8
            verticalLayoutDirection: ListView.BottomToTop

            delegate: Item {
                width: messageList.width
                height: messageBubble.height + 8

                Rectangle {
                    id: messageBubble
                    width: Math.min(messageContent.implicitWidth + 24, parent.width * 0.75)
                    height: messageContent.height + 16
                    radius: 12
                    color: model.outgoing ? "#0084ff" : "#e4e6eb"
                    anchors.right: model.outgoing ? parent.right : undefined
                    anchors.left: model.outgoing ? undefined : parent.left
                    anchors.margins: 8

                    ColumnLayout {
                        id: messageContent
                        anchors.centerIn: parent
                        width: parent.width - 24
                        spacing: 4

                        Label {
                            text: model.body
                            wrapMode: Text.Wrap
                            color: model.outgoing ? "white" : "black"
                            Layout.fillWidth: true
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 4

                            Label {
                                text: Qt.formatTime(model.timestamp, "hh:mm")
                                font.pixelSize: 10
                                color: model.outgoing ? "#ffffff80" : "#00000080"
                            }

                            // Delivery status for outgoing messages
                            Label {
                                visible: model.outgoing
                                text: model.delivered ? "\u2713\u2713" : "\u2713"
                                font.pixelSize: 10
                                color: model.outgoing ? "#ffffff80" : "#00000080"
                            }
                        }
                    }
                }
            }

            // Scroll to bottom on new messages
            onCountChanged: {
                Qt.callLater(function() {
                    messageList.positionViewAtBeginning()
                })
            }
        }

        // Input area
        Rectangle {
            Layout.fillWidth: true
            height: inputRow.height + 16
            color: "#f0f0f0"

            RowLayout {
                id: inputRow
                anchors.fill: parent
                anchors.margins: 8
                spacing: 8

                TextField {
                    id: messageInput
                    Layout.fillWidth: true
                    placeholderText: qsTr("Type a message...")

                    // Send typing notifications
                    onTextChanged: {
                        if (text.length > 0) {
                            XmppClient.messages.sendChatState(chatPage.jid, "composing")
                        } else {
                            XmppClient.messages.sendChatState(chatPage.jid, "paused")
                        }
                    }

                    onAccepted: sendButton.clicked()

                    // Clear typing state when leaving
                    Component.onDestruction: {
                        XmppClient.messages.sendChatState(chatPage.jid, "gone")
                    }
                }

                Button {
                    id: sendButton
                    text: qsTr("Send")
                    enabled: messageInput.text.trim().length > 0

                    onClicked: {
                        if (messageInput.text.trim().length > 0) {
                            XmppClient.messages.sendMessage(chatPage.jid, messageInput.text.trim())
                            messageInput.text = ""
                        }
                    }
                }
            }
        }
    }

    // Chat state notifications
    Connections {
        target: XmppClient.messages

        function onChatStateReceived(jid, state) {
            if (jid === chatPage.jid) {
                typingIndicator.visible = (state === "composing")
            }
        }
    }

    // Mark messages as read when viewing
    Component.onCompleted: {
        conversation.markAllAsRead()
    }
}
