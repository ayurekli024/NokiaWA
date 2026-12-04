import QtQuick 1.1

Rectangle {
    id: root
    width: 360
    height: 560
    color: "#121b22"

    property string activeTab: "chats"
    property string currentJid: ""
    property string currentTitle: ""
    property string lastMsgId: ""

    property string viewStatusSender: ""
    property string viewStatusText: ""
    property string viewStatusImage: ""

    // --- SYMBIAN SİSTEM BARINDAN TETİKLENEN FONKSİYONLAR ---
    function switchToChats() {
        root.currentJid = "";
        root.activeTab = "chats";
        nativeInputBar.visible = false;
        waBridge.fetchChats();
    }

    function switchToStatuses() {
        root.currentJid = "";
        root.activeTab = "statuses";
        nativeInputBar.visible = false;
        waBridge.fetchStatuses();
    }

    function refreshCurrent() {
        if (root.activeTab === "chatDetail" && root.currentJid !== "") {
            waBridge.fetchMessages(root.currentJid);
        } else if (root.activeTab === "statuses") {
            waBridge.fetchStatuses();
        } else {
            waBridge.fetchChats();
        }
    }

    function handleSystemBack() {
        if (root.activeTab === "chatDetail") {
            switchToChats();
        } else if (root.activeTab === "statusViewer") {
            switchToStatuses();
        } else {
            Qt.quit();
        }
    }

    function triggerNativeSend() {
        var txt = nativeMsgEdit.text;
        if (txt !== "" && root.currentJid !== "") {
            waBridge.sendMessage(root.currentJid, txt);
            nativeMsgEdit.text = "";
        }
    }

    ListModel { id: chatsModel }
    ListModel { id: messagesModel }
    ListModel { id: statusesModel }

    Connections {
        target: waBridge
        onChatsReceived: {
            try {
                var list = JSON.parse(jsonString);
                chatsModel.clear();
                for (var i = 0; i < list.length; i++) {
                    var cleanLast = (list[i].lastMessage || "").replace(/[\r\n]+/g, " ");
                    chatsModel.append({
                        "jid": list[i].jid,
                        "name": list[i].name || list[i].jid,
                        "lastMessage": cleanLast
                    });
                }
            } catch (e) {}
        }
        onMessagesReceived: {
            try {
                var msgs = JSON.parse(jsonString);
                var latest = msgs.length > 0 ? msgs[msgs.length - 1].id : "";
                if (latest === root.lastMsgId && messagesModel.count === msgs.length) return;

                root.lastMsgId = latest;
                messagesModel.clear();
                for (var i = 0; i < msgs.length; i++) {
                    messagesModel.append({
                        "fromMe": msgs[i].fromMe,
                        "text": msgs[i].text || (msgs[i].imageUrl ? "[Fotoğraf]" : ""),
                        "imageUrl": msgs[i].imageUrl ? (waBridge.serverUrl + msgs[i].imageUrl) : ""
                    });
                }
                msgListView.positionViewAtEnd();
            } catch (e) {}
        }
        onStatusesReceived: {
            try {
                var stList = JSON.parse(jsonString);
                statusesModel.clear();
                for (var i = 0; i < stList.length; i++) {
                    var st = stList[i];
                    var preview = st.text ? st.text.replace(/[\r\n]+/g, " ") : (st.type === "image" ? "[Fotoğraf Durumu]" : "[Video Durumu]");
                    statusesModel.append({
                        "senderName": st.senderName || "Bilinmeyen",
                        "type": st.type || "text",
                        "preview": preview,
                        "fullText": st.text || "",
                        "imageUrl": st.imageUrl ? (waBridge.serverUrl + st.imageUrl) : ""
                    });
                }
            } catch (e) {}
        }
        onMessageSent: {
            if (success && root.currentJid !== "") {
                waBridge.fetchMessages(root.currentJid);
            }
        }
    }

    Timer {
        interval: 4000
        running: true
        repeat: true
        onTriggered: refreshCurrent()
    }

    // 1. EKRAN: SOHBET LİSTESİ
    Item {
        anchors.fill: parent
        visible: root.activeTab === "chats"

        Rectangle {
            id: topBar
            width: parent.width
            height: 38
            color: "#1a242b"

            Text {
                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                text: "Sohbetler"
                color: "#00a884"
                font.pixelSize: 17
                font.bold: true
            }
        }

        ListView {
            id: chatListView
            anchors.top: topBar.bottom
            anchors.bottom: parent.bottom
            width: parent.width
            clip: true
            model: chatsModel

            delegate: Rectangle {
                width: chatListView.width
                height: 60
                clip: true
                color: chatMouse.pressed ? "#2a3942" : "#121b22"

                Column {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
                    spacing: 3

                    Text {
                        text: model.name
                        color: "#e9edef"
                        font.pixelSize: 16
                        font.bold: true
                        elide: Text.ElideRight
                        maximumLineCount: 1
                        width: parent.width
                    }
                    Text {
                        text: model.lastMessage
                        color: "#8696a0"
                        font.pixelSize: 13
                        elide: Text.ElideRight
                        maximumLineCount: 1
                        width: parent.width
                    }
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    width: parent.width
                    height: 1
                    color: "#1f2c34"
                }

                MouseArea {
                    id: chatMouse
                    anchors.fill: parent
                    onClicked: {
                        root.currentJid = model.jid;
                        root.currentTitle = model.name;
                        root.lastMsgId = "";
                        messagesModel.clear();
                        root.activeTab = "chatDetail";
                        nativeInputBar.visible = true;
                        waBridge.fetchMessages(model.jid);
                    }
                }
            }
        }
    }

    // 2. EKRAN: MESAJLAŞMA DETAYI
    Item {
        anchors.fill: parent
        visible: root.activeTab === "chatDetail"

        Rectangle {
            id: detailHeader
            width: parent.width
            height: 38
            color: "#1a242b"

            Text {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.margins: 12
                anchors.verticalCenter: parent.verticalCenter
                text: root.currentTitle
                color: "#ffffff"
                font.pixelSize: 16
                font.bold: true
                elide: Text.ElideRight
                maximumLineCount: 1
            }
        }

        ListView {
            id: msgListView
            anchors.top: detailHeader.bottom
            anchors.bottom: parent.bottom
            width: parent.width
            clip: true
            spacing: 8
            model: messagesModel

            delegate: Item {
                id: msgRow
                width: msgListView.width
                height: bubble.height + 4

                property int maxBubbleWidth: Math.floor(msgRow.width * 0.80)

                Text {
                    id: widthMeasurer
                    text: model.text
                    font.pixelSize: 14
                    visible: false
                }

                Rectangle {
                    id: bubble
                    width: model.imageUrl !== ""
                           ? msgRow.maxBubbleWidth
                           : Math.min(Math.max(widthMeasurer.paintedWidth + 24, 48), msgRow.maxBubbleWidth)
                    height: msgCol.height + 16
                    radius: 8
                    color: model.fromMe ? "#005c4b" : "#202c33"
                    anchors.right: model.fromMe ? parent.right : undefined
                    anchors.left: model.fromMe ? undefined : parent.left
                    anchors.leftMargin: 10
                    anchors.rightMargin: 10

                    Column {
                        id: msgCol
                        anchors.top: parent.top
                        anchors.topMargin: 8
                        anchors.left: parent.left
                        anchors.leftMargin: 10
                        width: bubble.width - 20
                        spacing: 6

                        Image {
                            visible: model.imageUrl !== ""
                            source: model.imageUrl
                            width: parent.width
                            height: visible ? 140 : 0
                            fillMode: Image.PreserveAspectFit
                        }

                        Text {
                            id: msgText
                            text: model.text
                            color: "#e9edef"
                            font.pixelSize: 14
                            wrapMode: Text.Wrap
                            width: parent.width
                        }
                    }
                }
            }
        }
    }

    // 3. EKRAN: DURUMLAR LİSTESİ
    Item {
        anchors.fill: parent
        visible: root.activeTab === "statuses"

        Rectangle {
            id: statusTopBar
            width: parent.width
            height: 38
            color: "#1a242b"

            Text {
                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                text: "Durumlar (Son 24s)"
                color: "#00a884"
                font.pixelSize: 17
                font.bold: true
            }
        }

        Text {
            anchors.centerIn: parent
            text: "Son 24 saatte paylaşılan durum yok."
            color: "#8696a0"
            font.pixelSize: 14
            visible: statusesModel.count === 0
        }

        ListView {
            id: statusListView
            anchors.top: statusTopBar.bottom
            anchors.bottom: parent.bottom
            width: parent.width
            clip: true
            model: statusesModel

            delegate: Rectangle {
                width: statusListView.width
                height: 60
                clip: true
                color: stMouse.pressed ? "#2a3942" : "#121b22"

                Rectangle {
                    id: ringIcon
                    width: 38
                    height: 38
                    radius: 19
                    color: "#1f2c34"
                    border.color: "#00a884"
                    border.width: 2
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        anchors.centerIn: parent
                        text: model.type === "image" ? "IMG" : (model.type === "video" ? "VID" : "TXT")
                        color: "#00a884"
                        font.pixelSize: 11
                        font.bold: true
                    }
                }

                Column {
                    anchors.left: ringIcon.right
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12
                    spacing: 3

                    Text {
                        text: model.senderName
                        color: "#e9edef"
                        font.pixelSize: 16
                        font.bold: true
                        elide: Text.ElideRight
                        maximumLineCount: 1
                        width: parent.width
                    }
                    Text {
                        text: model.preview
                        color: "#8696a0"
                        font.pixelSize: 13
                        elide: Text.ElideRight
                        maximumLineCount: 1
                        width: parent.width
                    }
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    width: parent.width
                    height: 1
                    color: "#1f2c34"
                }

                MouseArea {
                    id: stMouse
                    anchors.fill: parent
                    onClicked: {
                        root.viewStatusSender = model.senderName;
                        root.viewStatusText = model.fullText;
                        root.viewStatusImage = model.imageUrl;
                        root.activeTab = "statusViewer";
                    }
                }
            }
        }
    }

    // 4. EKRAN: TAM EKRAN DURUM GÖRÜNTÜLEYİCİ
    Rectangle {
        anchors.fill: parent
        color: "#0b141a"
        visible: root.activeTab === "statusViewer"

        Rectangle {
            width: parent.width
            height: 38
            color: "#1a242b"
            Text {
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: 12
                text: root.viewStatusSender
                color: "#00a884"
                font.pixelSize: 16
                font.bold: true
            }
        }

        Column {
            anchors.centerIn: parent
            width: parent.width - 24
            spacing: 12

            Image {
                visible: root.viewStatusImage !== ""
                source: root.viewStatusImage
                width: parent.width
                height: visible ? 260 : 0
                fillMode: Image.PreserveAspectFit
            }

            Text {
                text: root.viewStatusText
                color: "#ffffff"
                font.pixelSize: 17
                wrapMode: Text.Wrap
                horizontalAlignment: Text.AlignHCenter
                width: parent.width
            }
        }
    }

    Component.onCompleted: {
        waBridge.fetchChats();
        waBridge.fetchStatuses();
    }
}