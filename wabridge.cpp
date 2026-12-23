#include "wabridge.h"
#include <QNetworkRequest>
#include <QUrl>
#include <QTimer>
#include <QRegExp>
#include <QSettings>
#include <QDir>
#include <QFile>
#include <QTextStream>

static int s_lastSeq = -1;
static bool s_isInChatView = false;

WABridge::WABridge(QObject *parent) : QObject(parent)
{
    manager = new QNetworkAccessManager(this);

    QSettings settings("KarSoft", "Nokia WA");
    m_serverUrl = settings.value("serverUrl", "http://192.168.1.25:3000").toString();

    reloadAccessKey();

    m_isBackground = false;
    m_pollTimer = new QTimer(this);
    m_pollTimer->setInterval(1500);
    connect(m_pollTimer, SIGNAL(timeout()), this, SLOT(fetchStatuses()));
    m_pollTimer->start();
}


void WABridge::reloadAccessKey()
{
    QString dirPath = "C:/Data/NokiaWA";
    QDir dir(dirPath);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QString keyFilePath = dirPath + "/sifre.txt";
    QFile file(keyFilePath);
    QString newKey;

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        newKey = in.readAll().trimmed();
        file.close();
    } else {
        // Dosya henuz yoksa bos bir sablon olustur
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            file.close();
        }
    }

    if (m_accessKey != newKey) {
        m_accessKey = newKey;
        emit accessKeyChanged();
    }
}

QString WABridge::accessKey() const
{
    return m_accessKey;
}

void WABridge::applyAuthHeader(QNetworkRequest &req) const
{
    req.setAttribute(QNetworkRequest::CacheLoadControlAttribute, QNetworkRequest::AlwaysNetwork);
    if (!m_accessKey.isEmpty()) {
        req.setRawHeader("x-access-key", m_accessKey.toUtf8());
    }
}

QString WABridge::serverUrl() const
{
    return m_serverUrl;
}

void WABridge::setServerUrl(const QString &url)
{
    QString cleanUrl = url.trimmed();
    if (cleanUrl.isEmpty()) return;

    if (!cleanUrl.startsWith("http://", Qt::CaseInsensitive) &&
        !cleanUrl.startsWith("https://", Qt::CaseInsensitive)) {
        cleanUrl = "http://" + cleanUrl;
    }
    while (cleanUrl.endsWith('/')) {
        cleanUrl.chop(1);
    }

    if (m_serverUrl != cleanUrl) {
        m_serverUrl = cleanUrl;
        s_lastSeq = -1;

        QSettings settings("KarSoft", "Nokia WA");
        settings.setValue("serverUrl", m_serverUrl);
        settings.sync();

        emit serverUrlChanged();
    }
}

void WABridge::fetchChats()
{
    s_isInChatView = false;
    QNetworkRequest req(QUrl(m_serverUrl + "/api/chats"));
    applyAuthHeader(req);
    QNetworkReply *reply = manager->get(req);
    connect(reply, SIGNAL(finished()), this, SLOT(onChatsReply()));
}

void WABridge::onChatsReply()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    if (reply->error() == QNetworkReply::NoError) {
        emit chatsReceived(QString::fromUtf8(reply->readAll()));
    }
    reply->deleteLater();
}

void WABridge::fetchMessages(const QString &jid)
{
    if (jid.isEmpty()) return;
    m_activeChatJid = jid;
    s_isInChatView = true;

    QUrl url(m_serverUrl + "/api/messages");
    url.addQueryItem("jid", jid);

    QNetworkRequest req(url);
    req.setAttribute(QNetworkRequest::User, jid);
    applyAuthHeader(req);
    QNetworkReply *reply = manager->get(req);
    connect(reply, SIGNAL(finished()), this, SLOT(onMessagesReply()));
}

void WABridge::onMessagesReply()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    QString requestedJid = reply->request().attribute(QNetworkRequest::User).toString();
    if (requestedJid == m_activeChatJid) {
        if (reply->error() == QNetworkReply::NoError) {
            emit messagesReceived(QString::fromUtf8(reply->readAll()));
        } else {
            QString errJson = QString("{\"error\":\"%1 (URL: %2)\"}")
                                  .arg(reply->errorString().replace("\"", "'"),
                                       reply->url().toString());
            emit messagesReceived(errJson);
        }
    }
    reply->deleteLater();
}

void WABridge::fetchStatuses()
{
    QNetworkRequest updReq(QUrl(m_serverUrl + "/api/updates"));
    applyAuthHeader(updReq);
    updReq.setAttribute(QNetworkRequest::User, "updates_check");
    QNetworkReply *updReply = manager->get(updReq);
    connect(updReply, SIGNAL(finished()), this, SLOT(onStatusesReply()));

    QNetworkRequest stReq(QUrl(m_serverUrl + "/api/statuses"));
    applyAuthHeader(stReq);
    QNetworkReply *stReply = manager->get(stReq);
    connect(stReply, SIGNAL(finished()), this, SLOT(onStatusesReply()));
}

void WABridge::onStatusesReply()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    if (reply->error() == QNetworkReply::NoError) {
        QString payload = QString::fromUtf8(reply->readAll());
        QString tag = reply->request().attribute(QNetworkRequest::User).toString();

        if (tag == "updates_check") {
            QRegExp rx("\"seq\"\\s*:\\s*(\\d+)");
            if (rx.indexIn(payload) != -1) {
                int newSeq = rx.cap(1).toInt();
                if (s_lastSeq != -1 && newSeq != s_lastSeq) {
                    s_lastSeq = newSeq;
                    if (m_isBackground) {
			emit newMessageArrived("Nokia WA", "Yeni bir WhatsApp mesajiniz var");
		    } else if (s_isInChatView && !m_activeChatJid.isEmpty()) {
   			fetchMessages(m_activeChatJid);
		    } else {
    		  	fetchChats();
		    }

                } else {
                    s_lastSeq = newSeq;
                }
            }
        } else {
            emit statusesReceived(payload);
        }
    }
    reply->deleteLater();
}

void WABridge::sendMessage(const QString &jid, const QString &text)
{
    if (jid.isEmpty() || text.isEmpty()) return;
    QNetworkRequest req(QUrl(m_serverUrl + "/api/send"));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    applyAuthHeader(req);

    QString safeJid = jid;
    safeJid.replace("\"", "\\\"");
    QString safeText = text;
    safeText.replace("\\", "\\\\").replace("\"", "\\\"").replace("\n", "\\n");

    QByteArray payload = QString("{\"to\":\"%1\",\"message\":\"%2\"}").arg(safeJid, safeText).toUtf8();
    QNetworkReply *reply = manager->post(req, payload);
    connect(reply, SIGNAL(finished()), this, SLOT(onSendReply()));
}

void WABridge::onSendReply()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    bool ok = (reply->error() == QNetworkReply::NoError);
    emit messageSent(ok);
    reply->deleteLater();
}
void WABridge::setBackgroundMode(bool inBackground)
{
    m_isBackground = inBackground;
    // Arka planda 8 saniyede bir, on planda 1.5 saniyede bir kontrol et
    m_pollTimer->setInterval(inBackground ? 8000 : 1500);
}