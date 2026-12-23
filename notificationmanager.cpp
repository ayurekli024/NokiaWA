#include "notificationmanager.h"
#include <QApplication>
#include <QImage>
#include <QPainter>
#include <QSvgRenderer>
#include <QFile>

#ifdef Q_OS_SYMBIAN
#include "piglerapi.h"
#include <apgtask.h>
#include <w32std.h>
#include <coemain.h>
#endif

NotificationManager::NotificationManager(QObject *parent)
    : QObject(parent)
#ifdef Q_OS_SYMBIAN
    , iPigler(NULL)
    , iAudioPlayer(NULL)
    , iLastNotifUid(0)
#endif
{
#ifdef Q_OS_SYMBIAN
    iPigler = new PiglerAPI();
    if (iPigler) {
        iPigler->SetAppId(0xE847291A);
        TBuf<64> appName;
        appName.Copy(_L("Nokia WA"));
        iPigler->Init(appName);
    }
#endif
}

NotificationManager::~NotificationManager()
{
    clearNotifications();
#ifdef Q_OS_SYMBIAN
    if (iAudioPlayer) {
        iAudioPlayer->Stop();
        delete iAudioPlayer;
        iAudioPlayer = NULL;
    }
    if (iPigler) {
        iPigler->Close();
        delete iPigler;
        iPigler = NULL;
    }
#endif
}

void NotificationManager::showMessageNotification(const QString &senderName, const QString &messageText)
{
    QString title = senderName.isEmpty() ? "Nokia WA" : senderName;
    QString fullText = title + "\n" + messageText;
    if (fullText.length() > 250) {
        fullText = fullText.left(247) + "...";
    }

#ifdef Q_OS_SYMBIAN
    if (iPigler) {
        TBuf<256> textBuf;
        TPtrC textPtr(reinterpret_cast<const TUint16*>(fullText.utf16()), fullText.length());
        textBuf.Copy(textPtr);

        TInt uid = iPigler->SetNotification(iLastNotifUid, textBuf);
        if (uid > 0) {
            iLastNotifUid = uid;
            iPigler->SetLaunchAppOnTap(uid, ETrue);
            iPigler->SetRemoveOnTap(uid, ETrue);

            TInt iconSize = iPigler->GetBitmapSize();
            if (iconSize <= 0) iconSize = 68;

            QString svgPath = ":/nokiawa_icon.svg";
            if (!QFile::exists(svgPath)) {
                svgPath = "C:/Data/NokiaWA/nokiawa_icon.svg";
            }

            if (QFile::exists(svgPath)) {
                QImage img(iconSize, iconSize, QImage::Format_ARGB32);
                img.fill(Qt::transparent);

                QSvgRenderer renderer(svgPath);
                if (renderer.isValid()) {
                    QPainter painter(&img);
                    renderer.render(&painter);
                    painter.end();

                    TPtrC8 iconData(reinterpret_cast<const TUint8*>(img.bits()), img.byteCount());
                    iPigler->SetNotificationIcon(uid, iconData);
                }
            }
        }
    }

    // AAC / MP3 / WAV bildirim sesi cal
    QString soundPath = "C:\\Data\\NokiaWA\\notif.aac";
    if (!QFile::exists(soundPath)) {
        soundPath = "C:\\Data\\NokiaWA\\notif.mp3";
    }
    if (!QFile::exists(soundPath)) {
        soundPath = "C:\\Data\\NokiaWA\\notif.wav";
    }

    if (QFile::exists(soundPath)) {
        if (iAudioPlayer) {
            iAudioPlayer->Stop();
            delete iAudioPlayer;
            iAudioPlayer = NULL;
        }
        TPtrC pathPtr(reinterpret_cast<const TUint16*>(soundPath.utf16()), soundPath.length());
        TRAPD(err, iAudioPlayer = CMdaAudioPlayerUtility::NewFilePlayerL(pathPtr, *this));
        Q_UNUSED(err);
    } else {
        QApplication::beep();
    }
#else
    Q_UNUSED(fullText);
    QApplication::beep();
#endif
}

#ifdef Q_OS_SYMBIAN
void NotificationManager::MapcInitComplete(TInt aError, const TTimeIntervalMicroSeconds &aDuration)
{
    Q_UNUSED(aDuration);
    if (aError == KErrNone && iAudioPlayer) {
        iAudioPlayer->SetVolume(iAudioPlayer->MaxVolume());
        iAudioPlayer->Play();
    }
}

void NotificationManager::MapcPlayComplete(TInt aError)
{
    Q_UNUSED(aError);
}
#endif

void NotificationManager::clearNotifications()
{
#ifdef Q_OS_SYMBIAN
    if (iPigler && iLastNotifUid > 0) {
        iPigler->RemoveNotification(iLastNotifUid);
        iLastNotifUid = 0;
    }
#endif
}

void NotificationManager::bringToForeground()
{
#ifdef Q_OS_SYMBIAN
    CCoeEnv *env = CCoeEnv::Static();
    if (env) {
        TApaTask task(env->WsSession());
        task.SetWgId(env->RootWin().Identifier());
        task.BringToForeground();
    }
#else
    if (QWidget *w = QApplication::activeWindow()) {
        w->show();
        w->raise();
        w->activateWindow();
    }
#endif
}
