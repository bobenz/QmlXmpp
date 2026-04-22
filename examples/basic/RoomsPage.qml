import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QmlXmpp

Page {
    id: roomsPage
    title: qsTr("Group Chats")

    signal roomSelected(var room)
    signal back()

    header: ToolBar {
        RowLayout {
            anchors.fill: parent

            ToolButton {
                icon.name: "go-previous"
                text: qsTr("<")
                onClicked: roomsPage.back()
            }

            Label {
                text: qsTr("Group Chats (%1)").arg(XmppClient.muc.rooms.count)
                font.bold: true
                Layout.fillWidth: true
            }

            ToolButton {
                icon.name: "list-add"
                text: qsTr("+")
                onClicked: joinRoomDialog.open()
            }
        }
    }

    ListView {
        id: roomList
        anchors.fill: parent
        model: XmppClient.muc.rooms
        clip: true

        delegate: ItemDelegate {
            width: roomList.width
            height: 72

            RowLayout {
                anchors.fill: parent
                anchors.margins: 12
                spacing: 12

                // Room icon
                Rectangle {
                    width: 48
                    height: 48
                    radius: 8
                    color: model.room.isJoined ? "#4CAF50" : "#9E9E9E"

                    Label {
                        anchors.centerIn: parent
                        text: "#"
                        font.pixelSize: 24
                        font.bold: true
                        color: "white"
                    }
                }

                // Room info
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4

                    Label {
                        text: model.room.name || model.room.jid.split('@')[0]
                        font.bold: true
                        font.pixelSize: 16
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }

                    Label {
                        text: model.room.subject || model.room.jid
                        font.pixelSize: 12
                        color: "gray"
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }

                    Label {
                        text: model.room.isJoined
                              ? qsTr("%1 participants").arg(model.room.participants.count)
                              : qsTr("Not joined")
                        font.pixelSize: 11
                        color: model.room.isJoined ? "#4CAF50" : "orange"
                    }
                }

                // Leave button
                ToolButton {
                    icon.name: "list-remove"
                    text: qsTr("Leave")
                    visible: model.room.isJoined
                    onClicked: model.room.leave()
                }
            }

            onClicked: {
                if (model.room.isJoined) {
                    roomsPage.roomSelected(model.room)
                } else {
                    model.room.join()
                }
            }
        }

        // Empty state
        Column {
            anchors.centerIn: parent
            spacing: 16
            visible: roomList.count === 0

            Label {
                text: qsTr("No group chats yet")
                color: "gray"
                font.pixelSize: 16
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Button {
                text: qsTr("Join a Room")
                anchors.horizontalCenter: parent.horizontalCenter
                onClicked: joinRoomDialog.open()
            }
        }
    }

    // Join room dialog
    Dialog {
        id: joinRoomDialog
        title: qsTr("Join Group Chat")
        standardButtons: Dialog.Ok | Dialog.Cancel
        anchors.centerIn: parent
        width: parent.width * 0.9

        ColumnLayout {
            anchors.fill: parent
            spacing: 12

            TextField {
                id: roomJidField
                placeholderText: qsTr("Room JID (e.g., room@conference.example.com)")
                Layout.fillWidth: true
            }

            TextField {
                id: nicknameField
                placeholderText: qsTr("Nickname")
                text: XmppClient.jid.split('@')[0]
                Layout.fillWidth: true
            }

            TextField {
                id: roomPasswordField
                placeholderText: qsTr("Password (optional)")
                echoMode: TextInput.Password
                Layout.fillWidth: true
            }
        }

        onAccepted: {
            if (roomJidField.text.length > 0 && nicknameField.text.length > 0) {
                XmppClient.muc.joinRoom(
                    roomJidField.text,
                    nicknameField.text,
                    roomPasswordField.text
                )
                roomJidField.text = ""
                roomPasswordField.text = ""
            }
        }
    }

    // Handle room invitations
    Connections {
        target: XmppClient.muc

        function onInvitationReceived(roomJid, inviter, reason) {
            invitationDialog.roomJid = roomJid
            invitationDialog.inviter = inviter
            invitationDialog.reason = reason
            invitationDialog.open()
        }
    }

    Dialog {
        id: invitationDialog
        property string roomJid: ""
        property string inviter: ""
        property string reason: ""

        title: qsTr("Room Invitation")
        standardButtons: Dialog.Yes | Dialog.No
        anchors.centerIn: parent

        ColumnLayout {
            spacing: 8

            Label {
                text: qsTr("%1 invited you to join:").arg(invitationDialog.inviter)
                wrapMode: Text.Wrap
            }

            Label {
                text: invitationDialog.roomJid
                font.bold: true
            }

            Label {
                text: invitationDialog.reason
                visible: invitationDialog.reason.length > 0
                color: "gray"
                wrapMode: Text.Wrap
            }
        }

        onAccepted: {
            roomJidField.text = roomJid
            joinRoomDialog.open()
        }
    }
}
