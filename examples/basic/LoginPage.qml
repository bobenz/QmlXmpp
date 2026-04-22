import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QmlXmpp

Page {
    id: loginPage
    title: qsTr("Login")

    signal loggedIn()

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 16
        width: parent.width * 0.8

        Label {
            text: qsTr("XMPP Client")
            font.pixelSize: 24
            font.bold: true
            Layout.alignment: Qt.AlignHCenter
        }

        TextField {
            id: jidField
            placeholderText: qsTr("JID (e.g., user@example.com)")
            Layout.fillWidth: true
            enabled: !connecting
        }

        TextField {
            id: passwordField
            placeholderText: qsTr("Password")
            echoMode: TextInput.Password
            Layout.fillWidth: true
            enabled: !connecting
            onAccepted: connectButton.clicked()
        }

        TextField {
            id: hostField
            placeholderText: qsTr("Server (optional)")
            Layout.fillWidth: true
            enabled: !connecting
        }

        Button {
            id: connectButton
            text: connecting ? qsTr("Connecting...") : qsTr("Connect")
            Layout.fillWidth: true
            enabled: jidField.text.length > 0 && passwordField.text.length > 0 && !connecting

            onClicked: {
                if (hostField.text.length > 0) {
                    XmppClient.connectToServer(jidField.text, passwordField.text, hostField.text)
                } else {
                    XmppClient.connectToServer(jidField.text, passwordField.text)
                }
            }
        }

        Label {
            id: statusLabel
            text: {
                switch (XmppClient.state) {
                case QmlXmpp.ConnectionState.Disconnected:
                    return qsTr("Disconnected")
                case QmlXmpp.ConnectionState.Connecting:
                    return qsTr("Connecting...")
                case QmlXmpp.ConnectionState.Connected:
                    return qsTr("Connected")
                }
            }
            color: XmppClient.state === QmlXmpp.ConnectionState.Connected ? "green" : "gray"
            Layout.alignment: Qt.AlignHCenter
        }
    }

    property bool connecting: XmppClient.state === QmlXmpp.ConnectionState.Connecting

    Connections {
        target: XmppClient

        function onConnectedChanged() {
            if (XmppClient.connected) {
                loginPage.loggedIn()
            }
        }
    }
}
