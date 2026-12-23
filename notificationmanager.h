#ifndef NOTIFICATIONMANAGER_H
#define NOTIFICATIONMANAGER_H

#include <QObject>
#include <QString>

#ifdef Q_OS_SYMBIAN
#include <mdaaudiosampleplayer.h>
class PiglerAPI;
#endif

class NotificationManager : public QObject
#ifdef Q_OS_SYMBIAN
    , public MMdaAudioPlayerCallback
#endif
{
    Q_OBJECT

public:
    explicit NotificationManager(QObject *parent = 0);
    ~NotificationManager();

public slots:
    void showMessageNotification(const QString &senderName, const QString &messageText);
    void clearNotifications();
    void bringToForeground();

signals:
    void notificationClicked();

#ifdef Q_OS_SYMBIAN
protected:
    void MapcInitComplete(TInt aError, const TTimeIntervalMicroSeconds &aDuration);
    void MapcPlayComplete(TInt aError);
#endif

private:
#ifdef Q_OS_SYMBIAN
    PiglerAPI *iPigler;
    CMdaAudioPlayerUtility *iAudioPlayer;
    int iLastNotifUid;
#endif
};

#endif // NOTIFICATIONMANAGER_H
