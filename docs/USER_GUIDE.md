# QmlXmpp User Guide

QmlXmpp is a Qt Quick/QML plugin that provides XMPP (Jabber) messaging capabilities for QML applications. It wraps the QXmpp library and exposes a clean, declarative API for building chat applications.

## Table of Contents

1. [Introduction](#introduction)
2. [Installation](#installation)
3. [Quick Start](#quick-start)
4. [Architecture Overview](#architecture-overview)
5. [API Reference](#api-reference)
   - [XmppClient](#xmppclient-singleton)
   - [RosterManager](#rostermanager)
   - [PresenceManager](#presencemanager)
   - [MessageManager](#messagemanager)
   - [MucManager](#mucmanager)
   - [VCardManager](#vcardmanager)
   - [FileTransferManager](#filetransfermanager)
   - [ArchiveManager](#archivemanager)
6. [Optional Features](#optional-features)
   - [OMEMO Encryption](#omemo-encryption)
   - [Voice/Video Calls](#voicevideo-calls)
7. [Enumerations](#enumerations)
8. [Complete Examples](#complete-examples)
9. [Best Practices](#best-practices)
10. [Troubleshooting](#troubleshooting)

---

## Introduction

### What is XMPP?

XMPP (Extensible Messaging and Presence Protocol), formerly known as Jabber, is an open communication protocol for message-oriented middleware. It enables near-real-time exchange of structured data between network entities.

### What QmlXmpp Provides

- **Connection Management**: Connect to any XMPP server with automatic server discovery
- **Contact Management**: Full roster (contacts list) support with presence tracking
- **1-to-1 Messaging**: Send and receive chat messages with delivery receipts
- **Group Chat (MUC)**: Join, create, and manage multi-user chat rooms
- **File Transfers**: Send and receive files between contacts
- **User Profiles**: vCard support for user profile information
- **Message History**: Server-side message archive retrieval (MAM)
- **Encryption** (optional): End-to-end encryption via OMEMO
- **Calls** (optional): Voice and video call support

---

## Installation

### Prerequisites

- **Qt 6.x** (Core, Quick, Qml modules)
- **QXmpp library** (Qt6 version) - https://github.com/qxmpp-project/qxmpp
- **CMake 3.16** or later
- **C++17** compatible compiler

### Building from Source

```bash
# Clone the repository
git clone https://github.com/your-repo/QmlXmpp.git
cd QmlXmpp

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake .. -DCMAKE_PREFIX_PATH="/path/to/qt6;/path/to/qxmpp"

# Build
make -j$(nproc)
```

### Build Options

| Option | Default | Description |
|--------|---------|-------------|
| `WITH_OMEMO` | ON | Enable OMEMO encryption support (requires QXmpp built with OMEMO) |
| `WITH_CALL` | OFF | Enable voice/video call support (requires GStreamer 1.0) |
| `BUILD_EXAMPLES` | OFF | Build the example chat application |

**Example with all options:**

```bash
cmake .. \
  -DCMAKE_PREFIX_PATH="/opt/qt6;/opt/qxmpp" \
  -DWITH_OMEMO=ON \
  -DWITH_CALL=ON \
  -DBUILD_EXAMPLES=ON
```

### Using in Your Project

**1. Add the plugin path to your QML engine:**

```cpp
#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    // Add QmlXmpp plugin path
    engine.addImportPath("/path/to/qmlxmpp/build");

    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
    return app.exec();
}
```

**2. Import in QML:**

```qml
import QmlXmpp
```

---

## Quick Start

Here's a minimal working example to get you started:

```qml
import QtQuick
import QtQuick.Controls
import QmlXmpp

ApplicationWindow {
    visible: true
    width: 400
    height: 600
    title: "XMPP Chat"

    Column {
        anchors.centerIn: parent
        spacing: 10
        visible: !XmppClient.connected

        TextField {
            id: jidField
            placeholderText: "user@example.com"
            width: 250
        }

        TextField {
            id: passwordField
            placeholderText: "Password"
            echoMode: TextInput.Password
            width: 250
        }

        Button {
            text: "Connect"
            width: 250
            onClicked: XmppClient.connectToServer(jidField.text, passwordField.text)
        }

        Label {
            text: XmppClient.lastError
            color: "red"
            visible: XmppClient.lastError.length > 0
        }
    }

    // Connected view
    Column {
        anchors.fill: parent
        visible: XmppClient.connected

        Label {
            text: "Connected as: " + XmppClient.jid
            padding: 10
        }

        ListView {
            width: parent.width
            height: parent.height - 100
            model: XmppClient.roster.model
            delegate: ItemDelegate {
                text: model.name || model.jid
                width: parent.width
            }
        }

        Button {
            text: "Disconnect"
            onClicked: XmppClient.disconnectFromServer()
        }
    }

    // Handle connection events
    Connections {
        target: XmppClient
        function onErrorOccurred(error) {
            console.log("Error:", error)
        }
    }
}
```

---

## Architecture Overview

### Component Hierarchy

```
┌─────────────────────────────────────────────────────────────┐
│                    XmppClient (Singleton)                   │
│              Main entry point for XMPP functionality        │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────────────┐ │
│  │RosterManager│  │PresenceMgr  │  │  MessageManager     │ │
│  │  - model    │  │  - status   │  │  - conversations    │ │
│  │  - contacts │  │  - text     │  │  - chat states      │ │
│  └─────────────┘  └─────────────┘  └─────────────────────┘ │
│                                                             │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────────────┐ │
│  │ MucManager  │  │VCardManager │  │FileTransferManager  │ │
│  │  - rooms    │  │  - profiles │  │  - activeTransfers  │ │
│  │  - invites  │  │  - avatars  │  │  - send/receive     │ │
│  └─────────────┘  └─────────────┘  └─────────────────────┘ │
│                                                             │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────────────┐ │
│  │ArchiveMgr  │  │ OmemoManager │  │   CallManager       │ │
│  │  - MAM     │  │  (optional)  │  │   (optional)        │ │
│  │  - history │  │  - E2E       │  │   - voice/video     │ │
│  └─────────────┘  └─────────────┘  └─────────────────────┘ │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

### Data Flow

1. **XmppClient** manages the connection and provides access to all sub-managers
2. Each **Manager** handles a specific aspect of XMPP functionality
3. **Models** (e.g., RosterModel, ConversationModel) expose data for QML ListViews
4. **Signals** notify your QML code of events (messages received, presence changes, etc.)

---

## API Reference

### XmppClient (Singleton)

The main entry point for XMPP functionality. Access via `XmppClient` in QML.

#### Properties

| Property | Type | Description |
|----------|------|-------------|
| `connected` | bool | Whether connected to the server |
| `jid` | string | Current user's JID (Jabber ID) |
| `state` | ConnectionState | Current connection state |
| `lastError` | string | Last error message |
| `ignoreSslErrors` | bool | Ignore SSL certificate errors (default: false) |
| `roster` | RosterManager | Contact list manager |
| `presence` | PresenceManager | Presence/status manager |
| `messages` | MessageManager | Messaging manager |
| `muc` | MucManager | Multi-User Chat manager |
| `vcard` | VCardManager | VCard/profile manager |
| `transfers` | FileTransferManager | File transfer manager |
| `archive` | ArchiveManager | Message archive manager |
| `omemo` | OmemoManager | OMEMO encryption (if enabled) |
| `calls` | CallManager | Voice/video calls (if enabled) |

#### Methods

```qml
// Connect with JID and password (auto-discovers server)
XmppClient.connectToServer(jid, password)

// Connect with explicit server and port
XmppClient.connectToServer(jid, password, host, port)

// Disconnect from server
XmppClient.disconnectFromServer()
```

#### Signals

```qml
Connections {
    target: XmppClient

    function onConnectedChanged() {
        console.log("Connection state:", XmppClient.connected)
    }

    function onStateChanged() {
        console.log("State:", XmppClient.state)
    }

    function onErrorOccurred(error) {
        console.log("Error:", error)
    }
}
```

---

### RosterManager

Manages the contact list. Access via `XmppClient.roster`.

#### Properties

| Property | Type | Description |
|----------|------|-------------|
| `model` | RosterModel | List model for contacts |
| `count` | int | Number of contacts |

#### Methods

```qml
// Add a contact
XmppClient.roster.addContact(jid, name, groups)

// Remove a contact
XmppClient.roster.removeContact(jid)

// Rename a contact
XmppClient.roster.renameContact(jid, newName)

// Subscribe to a contact's presence
XmppClient.roster.subscribe(jid, reason)

// Unsubscribe from a contact
XmppClient.roster.unsubscribe(jid, reason)

// Accept a subscription request
XmppClient.roster.acceptSubscription(jid, reason)

// Refuse a subscription request
XmppClient.roster.refuseSubscription(jid, reason)
```

#### Signals

```qml
Connections {
    target: XmppClient.roster

    function onContactAdded(contact) { }
    function onContactChanged(contact) { }
    function onContactRemoved(jid) { }
    function onSubscriptionReceived(jid, reason) { }
}
```

#### RosterModel Roles

Use these roles in ListView delegates:

| Role | Type | Description |
|------|------|-------------|
| `jid` | string | Contact's JID |
| `name` | string | Display name |
| `groups` | list | Groups the contact belongs to |
| `subscription` | SubscriptionType | Subscription state |
| `presenceStatus` | PresenceStatus | Online status |
| `statusText` | string | Status message |
| `avatarUrl` | url | Avatar image URL |

#### Example: Contact List with Presence

```qml
ListView {
    model: XmppClient.roster.model
    delegate: ItemDelegate {
        width: parent.width
        height: 64

        Row {
            anchors.fill: parent
            anchors.margins: 8
            spacing: 12

            // Presence indicator
            Rectangle {
                width: 12; height: 12; radius: 6
                anchors.verticalCenter: parent.verticalCenter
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

            Column {
                Text {
                    text: model.name || model.jid
                    font.bold: true
                }
                Text {
                    text: model.statusText || ""
                    color: "gray"
                    font.pixelSize: 12
                }
            }
        }

        onClicked: openChat(model.jid)
    }
}
```

---

### PresenceManager

Manages your online presence. Access via `XmppClient.presence`.

#### Properties

| Property | Type | Description |
|----------|------|-------------|
| `status` | PresenceStatus | Current presence status |
| `statusText` | string | Current status message |

#### Methods

```qml
// Set presence with status and text
XmppClient.presence.setPresence(status, statusText)

// Convenience methods
XmppClient.presence.setOnline(statusText)
XmppClient.presence.setAway(statusText)
XmppClient.presence.setDoNotDisturb(statusText)
XmppClient.presence.setExtendedAway(statusText)
XmppClient.presence.setInvisible()
```

#### Example: Status Selector

```qml
ComboBox {
    model: [
        { text: "Online", status: QmlXmpp.PresenceStatus.Online },
        { text: "Away", status: QmlXmpp.PresenceStatus.Away },
        { text: "Do Not Disturb", status: QmlXmpp.PresenceStatus.DoNotDisturb },
        { text: "Invisible", status: QmlXmpp.PresenceStatus.Invisible }
    ]
    textRole: "text"
    onCurrentIndexChanged: {
        XmppClient.presence.setPresence(model[currentIndex].status, "")
    }
}
```

---

### MessageManager

Handles sending and receiving messages. Access via `XmppClient.messages`.

#### Methods

```qml
// Send a message
XmppClient.messages.sendMessage(jid, body)

// Get conversation model for a contact
var conversation = XmppClient.messages.getConversation(jid)

// Send chat state (typing notifications)
XmppClient.messages.sendChatState(jid, state)
// States: "active", "composing", "paused", "inactive", "gone"
```

#### Signals

```qml
Connections {
    target: XmppClient.messages

    function onMessageReceived(message) {
        console.log("From:", message.from)
        console.log("Body:", message.body)
        console.log("Timestamp:", message.timestamp)
    }

    function onMessageSent(message) {
        console.log("Sent to:", message.to)
    }

    function onChatStateReceived(jid, state) {
        if (state === "composing") {
            console.log(jid, "is typing...")
        }
    }
}
```

#### ConversationModel Roles

| Role | Type | Description |
|------|------|-------------|
| `id` | string | Message ID |
| `from` | string | Sender JID |
| `to` | string | Recipient JID |
| `body` | string | Message content |
| `timestamp` | datetime | When message was sent/received |
| `outgoing` | bool | Whether message was sent by us |
| `delivered` | bool | Whether message was delivered |
| `read` | bool | Whether message was read |
| `encrypted` | bool | Whether message was encrypted |

#### Example: Chat Interface

```qml
Page {
    property string contactJid
    property var conversation: XmppClient.messages.getConversation(contactJid)

    ColumnLayout {
        anchors.fill: parent

        // Message list
        ListView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: conversation
            verticalLayoutDirection: ListView.BottomToTop
            spacing: 8

            delegate: Rectangle {
                width: Math.min(msgText.implicitWidth + 24, parent.width * 0.75)
                height: msgText.height + 16
                anchors.right: model.outgoing ? parent.right : undefined
                anchors.margins: 8
                color: model.outgoing ? "#0084ff" : "#e4e6eb"
                radius: 12

                Column {
                    anchors.centerIn: parent
                    width: parent.width - 24

                    Text {
                        id: msgText
                        text: model.body
                        color: model.outgoing ? "white" : "black"
                        wrapMode: Text.Wrap
                        width: parent.width
                    }

                    Row {
                        Text {
                            text: Qt.formatTime(model.timestamp, "hh:mm")
                            font.pixelSize: 10
                            color: model.outgoing ? "#ffffff80" : "#00000080"
                        }
                        Text {
                            visible: model.outgoing
                            text: model.delivered ? " ✓✓" : " ✓"
                            font.pixelSize: 10
                            color: "#ffffff80"
                        }
                    }
                }
            }
        }

        // Input area
        RowLayout {
            Layout.fillWidth: true

            TextField {
                id: messageInput
                Layout.fillWidth: true
                placeholderText: "Type a message..."

                // Send typing indicator
                onTextChanged: {
                    XmppClient.messages.sendChatState(
                        contactJid,
                        text.length > 0 ? "composing" : "paused"
                    )
                }
            }

            Button {
                text: "Send"
                onClicked: {
                    if (messageInput.text.trim()) {
                        XmppClient.messages.sendMessage(contactJid, messageInput.text.trim())
                        messageInput.text = ""
                    }
                }
            }
        }
    }

    // Typing indicator
    Connections {
        target: XmppClient.messages
        function onChatStateReceived(jid, state) {
            if (jid === contactJid) {
                typingLabel.visible = (state === "composing")
            }
        }
    }
}
```

---

### MucManager

Manages Multi-User Chat (group chat) rooms. Access via `XmppClient.muc`.

#### Properties

| Property | Type | Description |
|----------|------|-------------|
| `rooms` | RoomModel | List of joined rooms |

#### Methods

```qml
// Join a room
var room = XmppClient.muc.joinRoom(roomJid, nickname, password)

// Leave a room
XmppClient.muc.leaveRoom(roomJid)

// Get a room by JID
var room = XmppClient.muc.getRoom(roomJid)
```

#### Signals

```qml
Connections {
    target: XmppClient.muc

    function onInvitationReceived(roomJid, inviter, reason) {
        console.log("Invited to", roomJid, "by", inviter)
    }

    function onRoomJoined(room) {
        console.log("Joined room:", room.jid)
    }

    function onRoomLeft(roomJid) {
        console.log("Left room:", roomJid)
    }
}
```

#### Room Object

```qml
// Room properties
room.jid           // Room JID
room.name          // Room name
room.subject       // Room subject/topic
room.nickname      // Your nickname in the room
room.isJoined      // Whether currently joined
room.participants  // RoomParticipantModel
room.messages      // ConversationModel for room messages

// Room methods
room.sendMessage(body)           // Send message to room
room.setSubject(subject)         // Change room subject
room.invite(jid, reason)         // Invite user to room
room.kick(nickname, reason)      // Kick participant
room.ban(jid, reason)            // Ban user from room
room.leave()                     // Leave the room
room.join()                      // Rejoin if disconnected
```

#### Room Signals

```qml
Connections {
    target: room

    function onParticipantJoined(nickname) { }
    function onParticipantLeft(nickname) { }
    function onSubjectChanged() { }
    function onMessageReceived(message) { }
}
```

#### RoomParticipantModel Roles

| Role | Type | Description |
|------|------|-------------|
| `nickname` | string | Participant's room nickname |
| `jid` | string | Real JID (if visible) |
| `affiliation` | Affiliation | Owner, Admin, Member, Outcast, None |
| `role` | Role | Moderator, Participant, Visitor, None |
| `status` | PresenceStatus | Presence status |
| `statusText` | string | Status message |

#### Example: Group Chat Room

```qml
Page {
    property var room

    ColumnLayout {
        anchors.fill: parent

        // Header with room info
        ToolBar {
            RowLayout {
                anchors.fill: parent

                Column {
                    Label { text: room.name || room.jid; font.bold: true }
                    Label { text: room.subject; font.pixelSize: 11; color: "gray" }
                }

                Label {
                    text: room.participants.count + " participants"
                }
            }
        }

        // Messages
        ListView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: room.messages
            verticalLayoutDirection: ListView.BottomToTop

            delegate: Column {
                // Show sender nickname for group chats
                Text {
                    text: model.from.split('/').pop()  // Extract nickname
                    font.bold: true
                    font.pixelSize: 11
                    visible: !model.outgoing
                }
                Text { text: model.body }
            }
        }

        // Input
        RowLayout {
            TextField {
                id: input
                Layout.fillWidth: true
            }
            Button {
                text: "Send"
                onClicked: {
                    room.sendMessage(input.text)
                    input.text = ""
                }
            }
        }
    }
}
```

---

### VCardManager

Manages user profiles. Access via `XmppClient.vcard`.

#### Properties

| Property | Type | Description |
|----------|------|-------------|
| `ownVCard` | VCard | Your profile information |

#### Methods

```qml
// Request a contact's vCard
XmppClient.vcard.requestVCard(jid)

// Update your vCard
XmppClient.vcard.setVCard(vcard)

// Get cached vCard (returns null if not cached)
var vcard = XmppClient.vcard.getCachedVCard(jid)
```

#### Signals

```qml
Connections {
    target: XmppClient.vcard

    function onVCardReceived(jid, vcard) {
        console.log("Got vCard for:", jid)
        console.log("Name:", vcard.fullName)
    }

    function onOwnVCardReceived() {
        console.log("My vCard loaded")
    }
}
```

#### VCard Properties

| Property | Type | Description |
|----------|------|-------------|
| `jid` | string | JID |
| `fullName` | string | Full name |
| `firstName` | string | First name |
| `lastName` | string | Last name |
| `middleName` | string | Middle name |
| `nickname` | string | Nickname |
| `email` | string | Email address |
| `birthday` | date | Birthday |
| `description` | string | About/bio |
| `url` | url | Website URL |
| `photo` | bytes | Avatar image data |
| `photoType` | string | Avatar MIME type |

#### Example: Update Profile

```qml
Button {
    text: "Update Profile"
    onClicked: {
        var vcard = XmppClient.vcard.ownVCard
        vcard.fullName = "John Doe"
        vcard.nickname = "johnd"
        vcard.email = "john@example.com"
        vcard.description = "Hello, I'm using QmlXmpp!"
        XmppClient.vcard.setVCard(vcard)
    }
}
```

---

### FileTransferManager

Handles file transfers. Access via `XmppClient.transfers`.

#### Properties

| Property | Type | Description |
|----------|------|-------------|
| `activeTransfers` | TransferModel | Active transfers |

#### Methods

```qml
// Send a file
var transfer = XmppClient.transfers.sendFile(jid, filePath)
```

#### Signals

```qml
Connections {
    target: XmppClient.transfers

    function onFileReceived(transfer) {
        console.log("Incoming file:", transfer.fileName)
        console.log("Size:", transfer.fileSize, "bytes")
        console.log("From:", transfer.jid)

        // Accept or reject
        transfer.accept("/path/to/save/" + transfer.fileName)
        // OR: transfer.cancel()
    }

    function onTransferProgress(transfer) {
        console.log("Progress:", transfer.progress, "%")
    }

    function onTransferCompleted(transfer) {
        console.log("Transfer completed:", transfer.fileName)
    }

    function onTransferFailed(transfer, error) {
        console.log("Transfer failed:", error)
    }
}
```

#### Transfer Object

| Property | Type | Description |
|----------|------|-------------|
| `id` | string | Transfer ID |
| `jid` | string | Remote party JID |
| `fileName` | string | File name |
| `filePath` | string | Local file path |
| `fileSize` | int | File size in bytes |
| `direction` | TransferDirection | Incoming or Outgoing |
| `state` | TransferState | Current state |
| `progress` | int | Progress percentage (0-100) |
| `bytesTransferred` | int | Bytes transferred so far |

**Transfer Methods:**

```qml
transfer.accept(savePath)  // Accept incoming transfer
transfer.cancel()          // Cancel transfer
```

#### TransferModel Roles

| Role | Type | Description |
|------|------|-------------|
| `transfer` | Transfer | The transfer object |
| `direction` | TransferDirection | Incoming/Outgoing |
| `fileName` | string | File name |
| `fileSize` | int | File size in bytes |
| `jid` | string | Remote party JID |
| `state` | TransferState | Current state |
| `progress` | int | Progress percentage |
| `bytesTransferred` | int | Bytes transferred |

#### Example: File Transfer UI

```qml
ListView {
    model: XmppClient.transfers.activeTransfers

    delegate: Rectangle {
        width: parent.width
        height: 80

        Column {
            padding: 10

            Row {
                spacing: 10

                Text {
                    text: model.direction === QmlXmpp.TransferDirection.Incoming
                          ? "↓" : "↑"
                    font.pixelSize: 20
                }

                Column {
                    Text { text: model.fileName; font.bold: true }
                    Text {
                        text: formatSize(model.fileSize)
                        font.pixelSize: 11
                        color: "gray"
                    }
                }
            }

            ProgressBar {
                width: parent.width - 20
                from: 0; to: 100
                value: model.progress
                visible: model.state === QmlXmpp.TransferState.InProgress
            }

            Row {
                spacing: 10
                visible: model.state === QmlXmpp.TransferState.Pending &&
                         model.direction === QmlXmpp.TransferDirection.Incoming

                Button {
                    text: "Accept"
                    onClicked: {
                        model.transfer.accept("/downloads/" + model.fileName)
                    }
                }
                Button {
                    text: "Reject"
                    onClicked: model.transfer.cancel()
                }
            }
        }
    }

    function formatSize(bytes) {
        if (bytes < 1024) return bytes + " B"
        if (bytes < 1024 * 1024) return (bytes / 1024).toFixed(1) + " KB"
        return (bytes / (1024 * 1024)).toFixed(1) + " MB"
    }
}
```

---

### ArchiveManager

Retrieves message history from the server (MAM - Message Archive Management). Access via `XmppClient.archive`.

#### Properties

| Property | Type | Description |
|----------|------|-------------|
| `available` | bool | Whether MAM is available on server |

#### Methods

```qml
// Query archive for a specific contact
XmppClient.archive.queryArchive(jid, startDate, endDate, maxResults)

// Query with message ID pagination
XmppClient.archive.queryArchiveWithId(jid, beforeId, afterId, maxResults)

// Query all messages (no contact filter)
XmppClient.archive.queryAllArchive(startDate, endDate, maxResults)
```

#### Signals

```qml
Connections {
    target: XmppClient.archive

    function onMessagesReceived(jid, messages) {
        console.log("Received", messages.length, "archived messages for", jid)
        for (var i = 0; i < messages.length; i++) {
            console.log(messages[i].timestamp, "-", messages[i].body)
        }
    }

    function onQueryComplete(queryId, complete, firstId, lastId) {
        console.log("Query complete, more available:", !complete)
    }
}
```

#### Example: Load Message History

```qml
Button {
    text: "Load History"
    onClicked: {
        var startDate = new Date()
        startDate.setMonth(startDate.getMonth() - 1)  // Last month

        XmppClient.archive.queryArchive(
            contactJid,
            startDate,
            new Date(),  // Now
            50           // Max 50 messages
        )
    }
}

Connections {
    target: XmppClient.archive
    function onMessagesReceived(jid, messages) {
        if (jid === contactJid) {
            // Prepend messages to conversation
            for (var msg of messages) {
                conversation.prependMessage(msg)
            }
        }
    }
}
```

---

## Optional Features

### OMEMO Encryption

OMEMO provides end-to-end encryption for messages. Requires building with `WITH_OMEMO=ON` and QXmpp built with OMEMO support.

#### Check Availability

```qml
if (typeof XmppClient.omemo !== "undefined") {
    console.log("OMEMO is available")
}
```

#### Methods

```qml
// Enable OMEMO
XmppClient.omemo.enable()

// Check if enabled
var enabled = XmppClient.omemo.enabled

// Get devices for a contact
var devices = XmppClient.omemo.getDevices(jid)

// Trust a device
XmppClient.omemo.trustDevice(jid, deviceId)

// Untrust a device
XmppClient.omemo.untrustDevice(jid, deviceId)

// Check trust
var trusted = XmppClient.omemo.isDeviceTrusted(jid, deviceId)

// Send encrypted message (automatic when enabled)
XmppClient.messages.sendMessage(jid, body)  // Will encrypt if OMEMO enabled
```

#### Signals

```qml
Connections {
    target: XmppClient.omemo

    function onDeviceAdded(jid, deviceId) {
        console.log("New device for", jid, ":", deviceId)
    }

    function onTrustChanged(jid, deviceId, trusted) {
        console.log("Trust changed for", deviceId, ":", trusted)
    }
}
```

---

### Voice/Video Calls

Voice and video calling support. Requires building with `WITH_CALL=ON` and GStreamer 1.0.

#### Check Availability

```qml
if (typeof XmppClient.calls !== "undefined") {
    console.log("Calls are available")
}
```

#### Properties

| Property | Type | Description |
|----------|------|-------------|
| `currentCall` | Call | Active call (or null) |
| `hasActiveCall` | bool | Whether there's an active call |

#### Methods

```qml
// Make a call
var call = XmppClient.calls.call(jid, withVideo)

// Accept incoming call
XmppClient.calls.acceptCall()

// Reject incoming call
XmppClient.calls.rejectCall()

// Hang up current call
XmppClient.calls.hangup()

// Toggle mute
XmppClient.calls.setMuted(muted)

// Toggle video
XmppClient.calls.setVideoEnabled(enabled)
```

#### Call Object

| Property | Type | Description |
|----------|------|-------------|
| `jid` | string | Remote party JID |
| `state` | CallState | Call state |
| `isIncoming` | bool | Whether call is incoming |
| `hasVideo` | bool | Whether call has video |
| `isMuted` | bool | Whether microphone is muted |
| `duration` | int | Call duration in seconds |

#### Signals

```qml
Connections {
    target: XmppClient.calls

    function onIncomingCall(call) {
        console.log("Incoming call from:", call.jid)
        console.log("Has video:", call.hasVideo)
        // Show accept/reject UI
    }

    function onCallStarted(call) {
        console.log("Call started with:", call.jid)
    }

    function onCallEnded(call) {
        console.log("Call ended, duration:", call.duration, "seconds")
    }

    function onCallFailed(call, error) {
        console.log("Call failed:", error)
    }
}
```

#### Example: Call UI

```qml
Item {
    // Incoming call notification
    Dialog {
        id: incomingCallDialog
        title: "Incoming Call"
        visible: false

        property var call: null

        Column {
            Label { text: "Call from: " + (incomingCallDialog.call?.jid || "") }
            Label {
                text: incomingCallDialog.call?.hasVideo ? "Video Call" : "Voice Call"
            }
        }

        standardButtons: Dialog.Yes | Dialog.No
        onAccepted: XmppClient.calls.acceptCall()
        onRejected: XmppClient.calls.rejectCall()
    }

    Connections {
        target: XmppClient.calls
        function onIncomingCall(call) {
            incomingCallDialog.call = call
            incomingCallDialog.open()
        }
    }

    // Active call UI
    Rectangle {
        visible: XmppClient.calls.hasActiveCall
        anchors.fill: parent
        color: "black"

        Column {
            anchors.centerIn: parent
            spacing: 20

            Label {
                text: XmppClient.calls.currentCall?.jid || ""
                color: "white"
                font.pixelSize: 24
            }

            Label {
                text: formatDuration(XmppClient.calls.currentCall?.duration || 0)
                color: "white"
            }

            Row {
                spacing: 20

                Button {
                    text: XmppClient.calls.currentCall?.isMuted ? "Unmute" : "Mute"
                    onClicked: {
                        var muted = XmppClient.calls.currentCall.isMuted
                        XmppClient.calls.setMuted(!muted)
                    }
                }

                Button {
                    text: "Hang Up"
                    onClicked: XmppClient.calls.hangup()
                }
            }
        }
    }

    function formatDuration(seconds) {
        var mins = Math.floor(seconds / 60)
        var secs = seconds % 60
        return mins + ":" + (secs < 10 ? "0" : "") + secs
    }
}
```

---

## Enumerations

All enums are in the `QmlXmpp` namespace.

### ConnectionState

```qml
QmlXmpp.ConnectionState.Disconnected  // Not connected
QmlXmpp.ConnectionState.Connecting    // Connection in progress
QmlXmpp.ConnectionState.Connected     // Successfully connected
```

### PresenceStatus

```qml
QmlXmpp.PresenceStatus.Online         // Available
QmlXmpp.PresenceStatus.Away           // Temporarily away
QmlXmpp.PresenceStatus.Chat           // Free for chat
QmlXmpp.PresenceStatus.DoNotDisturb   // Busy, do not disturb
QmlXmpp.PresenceStatus.ExtendedAway   // Away for extended period
QmlXmpp.PresenceStatus.Invisible      // Hidden from contacts
QmlXmpp.PresenceStatus.Offline        // Not connected
```

### MessageType

```qml
QmlXmpp.MessageType.Chat              // 1-to-1 chat message
QmlXmpp.MessageType.GroupChat         // Group chat message
QmlXmpp.MessageType.Error             // Error message
QmlXmpp.MessageType.Headline          // News/announcement
QmlXmpp.MessageType.Normal            // Normal message
```

### SubscriptionType

```qml
QmlXmpp.SubscriptionType.None         // No subscription
QmlXmpp.SubscriptionType.From         // They see your presence
QmlXmpp.SubscriptionType.To           // You see their presence
QmlXmpp.SubscriptionType.Both         // Mutual subscription
```

### TransferState

```qml
QmlXmpp.TransferState.Pending         // Waiting for acceptance
QmlXmpp.TransferState.Accepted        // Accepted, preparing transfer
QmlXmpp.TransferState.InProgress      // Transfer in progress
QmlXmpp.TransferState.Completed       // Successfully completed
QmlXmpp.TransferState.Failed          // Transfer failed
QmlXmpp.TransferState.Cancelled       // Cancelled by user
```

### TransferDirection

```qml
QmlXmpp.TransferDirection.Incoming    // Receiving file
QmlXmpp.TransferDirection.Outgoing    // Sending file
```

### CallState

```qml
QmlXmpp.CallState.Idle                // No active call
QmlXmpp.CallState.Ringing             // Incoming call ringing
QmlXmpp.CallState.Connecting          // Call connecting
QmlXmpp.CallState.Active              // Call in progress
QmlXmpp.CallState.Ended               // Call ended
```

### Affiliation (MUC)

```qml
QmlXmpp.Affiliation.None              // Regular visitor
QmlXmpp.Affiliation.Outcast           // Banned from room
QmlXmpp.Affiliation.Member            // Room member
QmlXmpp.Affiliation.Admin             // Room admin
QmlXmpp.Affiliation.Owner             // Room owner
```

### Role (MUC)

```qml
QmlXmpp.Role.None                     // No role (not in room)
QmlXmpp.Role.Visitor                  // Can read only
QmlXmpp.Role.Participant              // Can send messages
QmlXmpp.Role.Moderator                // Can kick/mute others
```

---

## Complete Examples

### Full Chat Application Structure

```qml
// main.qml
import QtQuick
import QtQuick.Controls
import QmlXmpp

ApplicationWindow {
    id: root
    visible: true
    width: 400
    height: 700
    title: "QmlXmpp Chat"

    property string currentChatJid: ""
    property var currentRoom: null

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: loginPage
    }

    Component {
        id: loginPage
        LoginPage {
            onLoggedIn: stackView.push(mainPage)
        }
    }

    Component {
        id: mainPage
        MainPage {
            onContactSelected: jid => {
                root.currentChatJid = jid
                stackView.push(chatPage)
            }
            onRoomSelected: room => {
                root.currentRoom = room
                stackView.push(roomChatPage)
            }
        }
    }

    Component {
        id: chatPage
        ChatPage {
            jid: root.currentChatJid
            onBack: stackView.pop()
        }
    }

    Component {
        id: roomChatPage
        RoomChatPage {
            room: root.currentRoom
            onBack: stackView.pop()
        }
    }

    // Global error handling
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

    Dialog {
        id: errorDialog
        property alias text: errorLabel.text
        title: "Error"
        standardButtons: Dialog.Ok
        anchors.centerIn: parent
        Label { id: errorLabel }
    }
}
```

---

## Best Practices

### 1. Handle Connection State Changes

Always monitor connection state and handle disconnections gracefully:

```qml
Connections {
    target: XmppClient

    function onStateChanged() {
        switch (XmppClient.state) {
        case QmlXmpp.ConnectionState.Disconnected:
            // Return to login, show reconnect option
            break
        case QmlXmpp.ConnectionState.Connecting:
            // Show loading indicator
            break
        case QmlXmpp.ConnectionState.Connected:
            // Navigate to main app
            break
        }
    }

    function onErrorOccurred(error) {
        // Show error to user
        console.error("XMPP Error:", error)
    }
}
```

### 2. Use Connections for Reactive Updates

QML's `Connections` component is the preferred way to handle signals:

```qml
// GOOD - Use Connections
Connections {
    target: XmppClient.messages
    function onMessageReceived(message) {
        // Handle message
    }
}

// AVOID - Direct property bindings to signals
// This doesn't work the same way
```

### 3. Clean Up Chat State

Send "gone" chat state when leaving a conversation:

```qml
Page {
    property string jid

    Component.onDestruction: {
        XmppClient.messages.sendChatState(jid, "gone")
    }
}
```

### 4. Handle Subscription Requests

Always handle subscription requests to maintain proper roster relationships:

```qml
Connections {
    target: XmppClient.roster

    function onSubscriptionReceived(jid, reason) {
        subscriptionDialog.jid = jid
        subscriptionDialog.open()
    }
}

Dialog {
    id: subscriptionDialog
    property string jid
    title: "Contact Request"
    standardButtons: Dialog.Yes | Dialog.No

    Label { text: subscriptionDialog.jid + " wants to add you" }

    onAccepted: {
        XmppClient.roster.acceptSubscription(jid)
        XmppClient.roster.subscribe(jid)  // Subscribe back
    }
    onRejected: {
        XmppClient.roster.refuseSubscription(jid)
    }
}
```

### 5. Optimize ListView Performance

For large message lists, use `verticalLayoutDirection: ListView.BottomToTop` and avoid expensive delegates:

```qml
ListView {
    model: conversation
    verticalLayoutDirection: ListView.BottomToTop
    cacheBuffer: 1000  // Pre-render off-screen items

    delegate: MessageDelegate {
        // Keep delegates simple
    }
}
```

---

## Troubleshooting

### Connection Issues

**"Authentication failed"**
- Check JID format (should be `user@domain.com`)
- Verify password is correct
- Ensure the account exists on the server

**"Server not found"**
- Try specifying the server explicitly:
  ```qml
  XmppClient.connectToServer(jid, password, "xmpp.example.com", 5222)
  ```
- Check network connectivity
- Verify DNS resolution for the domain

**"TLS required" / "Certificate error"**
- Ensure your server supports STARTTLS
- For self-signed certificates, see the section below

### Self-Signed Certificates

QmlXmpp provides built-in support for ignoring SSL certificate errors via the `ignoreSslErrors` property.

**Option 1: Using QML (Recommended)**

Set the `ignoreSslErrors` property before connecting:

```qml
// Set before connecting - ignores SSL certificate errors
XmppClient.ignoreSslErrors = true
XmppClient.connectToServer(jid, password)
```

This is the simplest approach and works directly from QML without any C++ code changes.

**Option 2: Add specific certificate to trusted store (for production)**

For production deployments, it's better to add your server's certificate to the trusted store in `main.cpp`:

```cpp
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QSslConfiguration>
#include <QSslCertificate>
#include <QFile>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Load your server's certificate
    QFile certFile(":/certs/server-certificate.pem");
    if (certFile.open(QIODevice::ReadOnly)) {
        QSslCertificate certificate(&certFile, QSsl::Pem);
        certFile.close();

        QSslConfiguration sslConfig = QSslConfiguration::defaultConfiguration();
        QList<QSslCertificate> caCerts = sslConfig.caCertificates();
        caCerts.append(certificate);
        sslConfig.setCaCertificates(caCerts);
        QSslConfiguration::setDefaultConfiguration(sslConfig);
    }

    QQmlApplicationEngine engine;
    // ...
}
```

**Exporting the server certificate:**

To get your server's certificate for Option 2:

```bash
# Using OpenSSL (STARTTLS on port 5222)
openssl s_client -connect xmpp.example.com:5222 -starttls xmpp \
    </dev/null 2>/dev/null | openssl x509 -outform PEM > server-certificate.pem

# Or for direct TLS connection (port 5223)
openssl s_client -connect xmpp.example.com:5223 \
    </dev/null 2>/dev/null | openssl x509 -outform PEM > server-certificate.pem
```

### Roster Not Loading

1. The roster is fetched automatically after connection
2. Wait for `XmppClient.connected` to be true
3. Check `XmppClient.roster.count` or model length
4. Some servers require presence to be sent first (usually automatic)

### Messages Not Delivering

1. Check subscription status with the contact (should be `Both`)
2. Verify the contact is online
3. Check `XmppClient.lastError` for details
4. Ensure the JID is complete (user@domain)

### MUC Room Issues

**"Room not found"**
- Ensure the room exists or you have permission to create it
- Room JIDs typically use `room@conference.domain.com` format

**"Nickname conflict"**
- Someone else is using your nickname
- Try a different nickname when joining

**"Not authorized"**
- Room may be password-protected
- Room may be member-only

### File Transfers Failing

1. NAT traversal issues - consider using TURN server
2. Large files may timeout - check server limits
3. Both parties need to be online simultaneously

### OMEMO Issues

**"No OMEMO devices"**
- The contact may not have OMEMO enabled
- Try refreshing device list: `XmppClient.omemo.refreshDevices(jid)`

**"Encryption failed"**
- Ensure devices are trusted
- Check if QXmpp was built with OMEMO support

### Debug Logging

Enable QXmpp logging for detailed debugging:

```cpp
// In main.cpp
#include <QXmppLogger.h>

int main(int argc, char *argv[])
{
    QXmppLogger::getLogger()->setLoggingType(QXmppLogger::StdoutLogging);
    QXmppLogger::getLogger()->setMessageTypes(QXmppLogger::AnyMessage);
    // ...
}
```

---

## License

QmlXmpp is provided under the same license as QXmpp (LGPL 2.1 or later).

## Resources

- **QXmpp Documentation**: https://doc.qxmpp.org/
- **XMPP Standards**: https://xmpp.org/extensions/
- **Qt Quick Documentation**: https://doc.qt.io/qt-6/qtquick-index.html
