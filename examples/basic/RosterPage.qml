import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QmlXmpp

Page {
    id: rosterPage
    title: qsTr("Contacts")

    signal contactSelected(string jid)
    signal logout()

    header: ToolBar {
        RowLayout {
            anchors.fill: parent

            Label {
                text: qsTr("Contacts (%1)").arg(XmppClient.roster.count)
                font.bold: true
                Layout.fillWidth: true
                Layout.leftMargin: 16
            }

            // Presence selector
            ComboBox {
                id: presenceCombo
                model: [
                    { text: qsTr("Online"), status: QmlXmpp.PresenceStatus.Online },
                    { text: qsTr("Away"), status: QmlXmpp.PresenceStatus.Away },
                    { text: qsTr("Do Not Disturb"), status: QmlXmpp.PresenceStatus.DoNotDisturb },
                    { text: qsTr("Invisible"), status: QmlXmpp.PresenceStatus.Invisible }
                ]
                textRole: "text"
                onCurrentIndexChanged: {
                    if (currentIndex >= 0) {
                        XmppClient.presence.setPresence(model[currentIndex].status, "")
                    }
                }
            }

            ToolButton {
                icon.name: "list-add"
                text: qsTr("+")
                onClicked: addContactDialog.open()
            }

            ToolButton {
                icon.name: "system-log-out"
                text: qsTr("Logout")
                onClicked: rosterPage.logout()
            }
        }
    }

    ListView {
        id: rosterList
        anchors.fill: parent
        model: XmppClient.roster.model
        clip: true

        delegate: ItemDelegate {
            width: rosterList.width
            height: 64

            RowLayout {
                anchors.fill: parent
                anchors.margins: 8
                spacing: 12

                // Presence indicator
                Rectangle {
                    width: 12
                    height: 12
                    radius: 6
                    color: {
                        switch (model.presenceStatus) {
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

                // Avatar placeholder
                Rectangle {
                    width: 48
                    height: 48
                    radius: 24
                    color: "#e0e0e0"

                    Label {
                        anchors.centerIn: parent
                        text: (model.name || model.jid).charAt(0).toUpperCase()
                        font.pixelSize: 20
                        font.bold: true
                    }
                }

                // Contact info
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    Label {
                        text: model.name || model.jid
                        font.bold: true
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }

                    Label {
                        text: model.statusText || model.jid
                        font.pixelSize: 12
                        color: "gray"
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                }
            }

            onClicked: rosterPage.contactSelected(model.jid)
        }

        // Empty state
        Label {
            anchors.centerIn: parent
            text: qsTr("No contacts yet")
            visible: rosterList.count === 0
            color: "gray"
        }
    }

    // Add contact dialog
    Dialog {
        id: addContactDialog
        title: qsTr("Add Contact")
        standardButtons: Dialog.Ok | Dialog.Cancel
        anchors.centerIn: parent

        ColumnLayout {
            spacing: 8

            TextField {
                id: newContactJid
                placeholderText: qsTr("JID (e.g., friend@example.com)")
                Layout.fillWidth: true
            }

            TextField {
                id: newContactName
                placeholderText: qsTr("Name (optional)")
                Layout.fillWidth: true
            }
        }

        onAccepted: {
            if (newContactJid.text.length > 0) {
                XmppClient.roster.addContact(newContactJid.text, newContactName.text, [])
                XmppClient.roster.subscribe(newContactJid.text)
                newContactJid.text = ""
                newContactName.text = ""
            }
        }
    }

    // Subscription request handler
    Connections {
        target: XmppClient.roster

        function onSubscriptionReceived(jid) {
            subscriptionDialog.jid = jid
            subscriptionDialog.open()
        }
    }

    Dialog {
        id: subscriptionDialog
        property string jid: ""
        title: qsTr("Subscription Request")
        standardButtons: Dialog.Yes | Dialog.No
        anchors.centerIn: parent

        Label {
            text: qsTr("%1 wants to add you as a contact").arg(subscriptionDialog.jid)
        }

        onAccepted: {
            XmppClient.roster.acceptSubscription(jid)
            XmppClient.roster.subscribe(jid)
        }

        onRejected: {
            XmppClient.roster.refuseSubscription(jid)
        }
    }
}
