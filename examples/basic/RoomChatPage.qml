import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QmlXmpp

Page {
    id: roomChatPage
    title: room ? room.name : ""

    required property var room
    signal back()

    header: ToolBar {
        RowLayout {
            anchors.fill: parent

            ToolButton {
                icon.name: "go-previous"
                text: qsTr("<")
                onClicked: roomChatPage.back()
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0

                Label {
                    text: room ? (room.name || room.jid) : ""
                    font.bold: true
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }

                Label {
                    text: room ? room.subject : ""
                    font.pixelSize: 11
                    color: "gray"
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                    visible: room && room.subject.length > 0
                }
            }

            ToolButton {
                icon.name: "system-users"
                text: room ? String(room.participants.count) : "0"
                onClicked: participantsDrawer.open()
            }

            ToolButton {
                icon.name: "document-properties"
                text: qsTr("...")
                onClicked: roomMenu.open()

                Menu {
                    id: roomMenu
                    y: parent.height

                    MenuItem {
                        text: qsTr("Change Subject")
                        onClicked: changeSubjectDialog.open()
                    }

                    MenuItem {
                        text: qsTr("Invite User")
                        onClicked: inviteUserDialog.open()
                    }

                    MenuSeparator {}

                    MenuItem {
                        text: qsTr("Leave Room")
                        onClicked: {
                            room.leave()
                            roomChatPage.back()
                        }
                    }
                }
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
            model: room ? room.messages : null
            clip: true
            spacing: 8
            verticalLayoutDirection: ListView.BottomToTop

            delegate: Item {
                width: messageList.width
                height: messageBubble.height + 8

                Rectangle {
                    id: messageBubble
                    width: Math.min(messageContent.implicitWidth + 24, parent.width * 0.8)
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

                        // Sender name (for group chat)
                        Label {
                            text: model.from.split('/').pop()
                            font.pixelSize: 11
                            font.bold: true
                            color: model.outgoing ? "#ffffffcc" : "#666666"
                            visible: !model.outgoing
                        }

                        Label {
                            text: model.body
                            wrapMode: Text.Wrap
                            color: model.outgoing ? "white" : "black"
                            Layout.fillWidth: true
                        }

                        Label {
                            text: Qt.formatTime(model.timestamp, "hh:mm")
                            font.pixelSize: 10
                            color: model.outgoing ? "#ffffff80" : "#00000080"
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
                    onAccepted: sendButton.clicked()
                }

                Button {
                    id: sendButton
                    text: qsTr("Send")
                    enabled: messageInput.text.trim().length > 0 && room && room.isJoined

                    onClicked: {
                        if (messageInput.text.trim().length > 0 && room) {
                            room.sendMessage(messageInput.text.trim())
                            messageInput.text = ""
                        }
                    }
                }
            }
        }
    }

    // Participants drawer
    Drawer {
        id: participantsDrawer
        edge: Qt.RightEdge
        width: parent.width * 0.7
        height: parent.height

        ColumnLayout {
            anchors.fill: parent
            spacing: 0

            ToolBar {
                Layout.fillWidth: true

                Label {
                    anchors.centerIn: parent
                    text: qsTr("Participants (%1)").arg(room ? room.participants.count : 0)
                    font.bold: true
                }
            }

            ListView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                model: room ? room.participants : null
                clip: true

                delegate: ItemDelegate {
                    width: parent.width
                    height: 56

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 12

                        // Presence indicator
                        Rectangle {
                            width: 10
                            height: 10
                            radius: 5
                            color: {
                                switch (model.status) {
                                case QmlXmpp.PresenceStatus.Online:
                                case QmlXmpp.PresenceStatus.Chat:
                                    return "green"
                                case QmlXmpp.PresenceStatus.Away:
                                case QmlXmpp.PresenceStatus.ExtendedAway:
                                    return "orange"
                                case QmlXmpp.PresenceStatus.DoNotDisturb:
                                    return "red"
                                default:
                                    return "gray"
                                }
                            }
                        }

                        // Avatar
                        Rectangle {
                            width: 40
                            height: 40
                            radius: 20
                            color: "#e0e0e0"

                            Label {
                                anchors.centerIn: parent
                                text: model.nickname.charAt(0).toUpperCase()
                                font.pixelSize: 16
                                font.bold: true
                            }
                        }

                        // Info
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 2

                            RowLayout {
                                Label {
                                    text: model.nickname
                                    font.bold: true
                                }

                                // Role/affiliation badge
                                Rectangle {
                                    width: roleBadge.width + 8
                                    height: roleBadge.height + 4
                                    radius: 3
                                    color: {
                                        switch (model.affiliation) {
                                        case QmlXmpp.Affiliation.Owner: return "#FF5722"
                                        case QmlXmpp.Affiliation.Admin: return "#2196F3"
                                        case QmlXmpp.Affiliation.Member: return "#4CAF50"
                                        default: return "transparent"
                                        }
                                    }
                                    visible: model.affiliation !== QmlXmpp.Affiliation.None

                                    Label {
                                        id: roleBadge
                                        anchors.centerIn: parent
                                        text: {
                                            switch (model.affiliation) {
                                            case QmlXmpp.Affiliation.Owner: return "Owner"
                                            case QmlXmpp.Affiliation.Admin: return "Admin"
                                            case QmlXmpp.Affiliation.Member: return "Member"
                                            default: return ""
                                            }
                                        }
                                        font.pixelSize: 9
                                        color: "white"
                                    }
                                }
                            }

                            Label {
                                text: model.statusText || ""
                                font.pixelSize: 11
                                color: "gray"
                                visible: model.statusText && model.statusText.length > 0
                            }
                        }
                    }
                }
            }
        }
    }

    // Change subject dialog
    Dialog {
        id: changeSubjectDialog
        title: qsTr("Change Room Subject")
        standardButtons: Dialog.Ok | Dialog.Cancel
        anchors.centerIn: parent

        TextField {
            id: newSubjectField
            width: parent.width
            placeholderText: qsTr("Enter new subject")
            text: room ? room.subject : ""
        }

        onAccepted: {
            if (room) {
                room.setSubject(newSubjectField.text)
            }
        }
    }

    // Invite user dialog
    Dialog {
        id: inviteUserDialog
        title: qsTr("Invite User")
        standardButtons: Dialog.Ok | Dialog.Cancel
        anchors.centerIn: parent

        ColumnLayout {
            spacing: 8

            TextField {
                id: inviteJidField
                placeholderText: qsTr("User JID")
                Layout.fillWidth: true
            }

            TextField {
                id: inviteReasonField
                placeholderText: qsTr("Reason (optional)")
                Layout.fillWidth: true
            }
        }

        onAccepted: {
            if (room && inviteJidField.text.length > 0) {
                room.invite(inviteJidField.text, inviteReasonField.text)
                inviteJidField.text = ""
                inviteReasonField.text = ""
            }
        }
    }

    // Handle room events
    Connections {
        target: room

        function onParticipantJoined(nickname) {
            console.log(nickname, "joined the room")
        }

        function onParticipantLeft(nickname) {
            console.log(nickname, "left the room")
        }

        function onSubjectChanged() {
            console.log("Subject changed to:", room.subject)
        }
    }
}
