#ifndef WABRIDGE_H
#define WABRIDGE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QString>
#include <QTimer>

class WABridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString serverUrl READ serverUrl WRITE setServerUrl NOTIFY serverUrlChanged)
    Q_PROPERTY(QString accessKey READ accessKey NOTIFY accessKeyChanged)

public:
    explicit WABridge(QObject *parent = 0);

    QString serverUrl() const;
    void setServerUrl(const QString &url);
    QString accessKey() const;

public slots:
    void reloadAccessKey();
    void fetchChats();
    void fetchMessages(const QString &jid);
    void fetchStatuses();
    void sendMessage(const QString &jid, const QString &text);
    void setBackgroundMode(bool inBackground);

signals:
    void serverUrlChanged();
    void accessKeyChanged();
    void chatsReceived(const QString &jsonString);
    void messagesReceived(const QString &jsonString);
    void statusesReceived(const QString &jsonString);
    void messageSent(bool success);
    void newMessageArrived(const QString &sender, const QString &text);

private slots:
    void onChatsReply();
    void onMessagesReply();
    void onStatusesReply();
    void onSendReply();

private:
    void applyAuthHeader(QNetworkRequest &req) const;

    QNetworkAccessManager *manager;
    QString m_serverUrl;
    QString m_accessKey;
    QString m_activeChatJid;
    QTimer *m_pollTimer;
    bool m_isBackground;
};

#endif // WABRIDGE_H
