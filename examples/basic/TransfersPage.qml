import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import QmlXmpp

Page {
    id: transfersPage
    title: qsTr("File Transfers")

    signal back()

    header: ToolBar {
        RowLayout {
            anchors.fill: parent

            ToolButton {
                icon.name: "go-previous"
                text: qsTr("<")
                onClicked: transfersPage.back()
            }

            Label {
                text: qsTr("File Transfers")
                font.bold: true
                Layout.fillWidth: true
            }

            ToolButton {
                icon.name: "document-send"
                text: qsTr("Send")
                onClicked: sendFileDialog.open()
            }
        }
    }

    ListView {
        id: transferList
        anchors.fill: parent
        model: XmppClient.transfers.activeTransfers
        clip: true
        spacing: 8

        delegate: Rectangle {
            width: transferList.width - 16
            height: transferContent.height + 24
            x: 8
            radius: 8
            color: "#f5f5f5"
            border.color: "#e0e0e0"
            border.width: 1

            ColumnLayout {
                id: transferContent
                anchors.fill: parent
                anchors.margins: 12
                spacing: 8

                // Header row
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    // Direction icon
                    Rectangle {
                        width: 40
                        height: 40
                        radius: 20
                        color: model.direction === QmlXmpp.TransferDirection.Incoming
                               ? "#4CAF50" : "#2196F3"

                        Label {
                            anchors.centerIn: parent
                            text: model.direction === QmlXmpp.TransferDirection.Incoming
                                  ? "\u2193" : "\u2191"
                            font.pixelSize: 20
                            color: "white"
                        }
                    }

                    // File info
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 2

                        Label {
                            text: model.fileName
                            font.bold: true
                            elide: Text.ElideMiddle
                            Layout.fillWidth: true
                        }

                        Label {
                            text: {
                                var size = model.fileSize
                                if (size < 1024) return size + " B"
                                if (size < 1024 * 1024) return (size / 1024).toFixed(1) + " KB"
                                return (size / (1024 * 1024)).toFixed(1) + " MB"
                            }
                            font.pixelSize: 12
                            color: "gray"
                        }

                        Label {
                            text: model.direction === QmlXmpp.TransferDirection.Incoming
                                  ? qsTr("From: %1").arg(model.jid)
                                  : qsTr("To: %1").arg(model.jid)
                            font.pixelSize: 11
                            color: "gray"
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }

                    // Status badge
                    Rectangle {
                        width: statusLabel.width + 16
                        height: statusLabel.height + 8
                        radius: 4
                        color: {
                            switch (model.state) {
                            case QmlXmpp.TransferState.Completed: return "#4CAF50"
                            case QmlXmpp.TransferState.Failed:
                            case QmlXmpp.TransferState.Cancelled: return "#F44336"
                            case QmlXmpp.TransferState.InProgress: return "#2196F3"
                            case QmlXmpp.TransferState.Pending: return "#FF9800"
                            default: return "#9E9E9E"
                            }
                        }

                        Label {
                            id: statusLabel
                            anchors.centerIn: parent
                            text: {
                                switch (model.state) {
                                case QmlXmpp.TransferState.Pending: return qsTr("Pending")
                                case QmlXmpp.TransferState.Accepted: return qsTr("Accepted")
                                case QmlXmpp.TransferState.InProgress: return qsTr("Transferring")
                                case QmlXmpp.TransferState.Completed: return qsTr("Completed")
                                case QmlXmpp.TransferState.Failed: return qsTr("Failed")
                                case QmlXmpp.TransferState.Cancelled: return qsTr("Cancelled")
                                default: return ""
                                }
                            }
                            font.pixelSize: 11
                            color: "white"
                        }
                    }
                }

                // Progress bar (for active transfers)
                ProgressBar {
                    Layout.fillWidth: true
                    from: 0
                    to: 100
                    value: model.progress
                    visible: model.state === QmlXmpp.TransferState.InProgress ||
                             model.state === QmlXmpp.TransferState.Accepted

                    Label {
                        anchors.centerIn: parent
                        text: model.progress + "%"
                        font.pixelSize: 10
                    }
                }

                // Action buttons
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    visible: model.state === QmlXmpp.TransferState.Pending &&
                             model.direction === QmlXmpp.TransferDirection.Incoming

                    Button {
                        text: qsTr("Accept")
                        Layout.fillWidth: true
                        onClicked: {
                            saveFileDialog.currentTransfer = model.transfer
                            saveFileDialog.currentFileName = model.fileName
                            saveFileDialog.open()
                        }
                    }

                    Button {
                        text: qsTr("Reject")
                        Layout.fillWidth: true
                        onClicked: model.transfer.cancel()
                    }
                }

                // Cancel button for active transfers
                Button {
                    text: qsTr("Cancel")
                    Layout.fillWidth: true
                    visible: model.state === QmlXmpp.TransferState.InProgress ||
                             model.state === QmlXmpp.TransferState.Accepted
                    onClicked: model.transfer.cancel()
                }

                // Error message
                Label {
                    text: model.errorString || ""
                    color: "#F44336"
                    font.pixelSize: 12
                    wrapMode: Text.Wrap
                    Layout.fillWidth: true
                    visible: model.state === QmlXmpp.TransferState.Failed &&
                             model.errorString && model.errorString.length > 0
                }
            }
        }

        // Empty state
        Column {
            anchors.centerIn: parent
            spacing: 16
            visible: transferList.count === 0

            Label {
                text: qsTr("No file transfers")
                color: "gray"
                font.pixelSize: 16
                anchors.horizontalCenter: parent.horizontalCenter
            }

            Label {
                text: qsTr("Send files to contacts using the Send button")
                color: "gray"
                font.pixelSize: 12
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }
    }

    // Send file dialog (select recipient)
    Dialog {
        id: sendFileDialog
        title: qsTr("Send File")
        standardButtons: Dialog.Cancel
        anchors.centerIn: parent
        width: parent.width * 0.9

        ColumnLayout {
            anchors.fill: parent
            spacing: 12

            Label {
                text: qsTr("Select a contact to send the file to:")
            }

            ListView {
                Layout.fillWidth: true
                Layout.preferredHeight: 200
                model: XmppClient.roster.model
                clip: true

                delegate: ItemDelegate {
                    width: parent.width
                    text: model.name || model.jid

                    onClicked: {
                        sendFileDialog.close()
                        filePickerDialog.targetJid = model.jid
                        filePickerDialog.open()
                    }
                }
            }
        }
    }

    // File picker dialog
    FileDialog {
        id: filePickerDialog
        property string targetJid: ""

        title: qsTr("Select File to Send")
        fileMode: FileDialog.OpenFile

        onAccepted: {
            if (targetJid.length > 0) {
                var filePath = selectedFile.toString().replace("file://", "")
                XmppClient.transfers.sendFile(targetJid, filePath)
            }
        }
    }

    // Save file dialog (for incoming transfers)
    FileDialog {
        id: saveFileDialog
        property var currentTransfer: null
        property string currentFileName: ""

        title: qsTr("Save File As")
        fileMode: FileDialog.SaveFile
        currentFile: currentFileName

        onAccepted: {
            if (currentTransfer) {
                var savePath = selectedFile.toString().replace("file://", "")
                currentTransfer.accept(savePath)
            }
        }
    }

    // Handle incoming transfer notifications
    Connections {
        target: XmppClient.transfers

        function onFileReceived(transfer) {
            incomingTransferNotification.transferInfo = {
                fileName: transfer.fileName,
                fileSize: transfer.fileSize,
                from: transfer.jid
            }
            incomingTransferNotification.open()
        }
    }

    // Incoming transfer notification dialog
    Dialog {
        id: incomingTransferNotification
        property var transferInfo: ({})

        title: qsTr("Incoming File Transfer")
        standardButtons: Dialog.Ok
        anchors.centerIn: parent

        ColumnLayout {
            spacing: 8

            Label {
                text: qsTr("You have a new incoming file transfer:")
                wrapMode: Text.Wrap
            }

            Label {
                text: qsTr("File: %1").arg(incomingTransferNotification.transferInfo.fileName || "")
                font.bold: true
            }

            Label {
                text: {
                    var size = incomingTransferNotification.transferInfo.fileSize || 0
                    if (size < 1024) return qsTr("Size: %1 B").arg(size)
                    if (size < 1024 * 1024) return qsTr("Size: %1 KB").arg((size / 1024).toFixed(1))
                    return qsTr("Size: %1 MB").arg((size / (1024 * 1024)).toFixed(1))
                }
            }

            Label {
                text: qsTr("From: %1").arg(incomingTransferNotification.transferInfo.from || "")
                color: "gray"
            }
        }
    }
}
