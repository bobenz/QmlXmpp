import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QmlXmpp

ApplicationWindow {
    id: root
    visible: true
    width: 400
    height: 700
    title: qsTr("QmlXmpp Example")

    // Track current chat contact
    property string currentChatJid: ""
    property var currentRoom: null

    // Stack for navigation
    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: loginPage
    }

    // Login page component
    Component {
        id: loginPage
        LoginPage {
            onLoggedIn: stackView.push(mainTabPage)
        }
    }

    // Main tab page (after login)
    Component {
        id: mainTabPage
        Page {
            header: TabBar {
                id: tabBar
                TabButton { text: qsTr("Contacts") }
                TabButton { text: qsTr("Rooms") }
                TabButton { text: qsTr("Transfers") }
            }

            footer: ToolBar {
                RowLayout {
                    anchors.fill: parent

                    Label {
                        text: XmppClient.jid
                        elide: Text.ElideMiddle
                        Layout.fillWidth: true
                        Layout.leftMargin: 8
                        font.pixelSize: 12
                        color: "gray"
                    }

                    ToolButton {
                        text: qsTr("Logout")
                        onClicked: {
                            XmppClient.disconnectFromServer()
                            stackView.pop()
                        }
                    }
                }
            }

            SwipeView {
                id: swipeView
                anchors.fill: parent
                currentIndex: tabBar.currentIndex
                interactive: false

                // Contacts tab
                RosterPage {
                    onContactSelected: function(jid) {
                        root.currentChatJid = jid
                        stackView.push(chatPage)
                    }
                    onLogout: {
                        XmppClient.disconnectFromServer()
                        stackView.pop(null)
                    }
                }

                // Rooms tab
                RoomsPage {
                    onRoomSelected: function(room) {
                        root.currentRoom = room
                        stackView.push(roomChatPage)
                    }
                    onBack: {} // Not used in tab view
                }

                // Transfers tab
                TransfersPage {
                    onBack: {} // Not used in tab view
                }
            }

            Binding {
                target: tabBar
                property: "currentIndex"
                value: swipeView.currentIndex
            }
        }
    }

    // Chat page component (1:1 chat)
    Component {
        id: chatPage
        ChatPage {
            jid: root.currentChatJid
            onBack: stackView.pop()
        }
    }

    // Room chat page component (group chat)
    Component {
        id: roomChatPage
        RoomChatPage {
            room: root.currentRoom
            onBack: stackView.pop()
        }
    }

    // Global connection handling
    Connections {
        target: XmppClient

        function onErrorOccurred(error) {
            errorDialog.text = error
            errorDialog.open()
        }

        function onConnectedChanged() {
            if (!XmppClient.connected && stackView.depth > 1) {
                stackView.pop(null)
            }
        }
    }

    // Message notification
    Connections {
        target: XmppClient.messages

        function onMessageReceived(message) {
            if (message.from !== root.currentChatJid) {
                // Show notification for messages from other contacts
                console.log("New message from:", message.from)
            }
        }
    }

    // Error dialog
    Dialog {
        id: errorDialog
        property alias text: errorLabel.text
        title: qsTr("Error")
        standardButtons: Dialog.Ok
        anchors.centerIn: parent

        Label {
            id: errorLabel
        }
    }
}
