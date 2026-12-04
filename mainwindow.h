#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtGui/QMainWindow>
#include <QtGui/QLabel>
#include <QtGui/QListWidget>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtScript/QScriptEngine>
#include <QtScript/QScriptValue>
#include "wabridge.h"

class NokiaWAWindow : public QMainWindow
{
    Q_OBJECT
public:
    NokiaWAWindow();

public slots:
    void showChats();
    void showStatuses();
    void refreshData();
    void onItemClicked(QListWidgetItem *item);
    void sendCurrentMessage();
    void onChatsLoaded(const QString &json);
    void onMessagesLoaded(const QString &json);
    void onStatusesLoaded(const QString &json);
    void onMessageSent(bool ok);

protected:
    void keyPressEvent(QKeyEvent *event);

private:
    WABridge waBridge;
    QLabel *headerLabel;
    QListWidget *listWidget;
    QWidget *inputContainer;
    QLineEdit *msgEdit;
    QPushButton *sendBtn;
    QString activeTab;
    QString currentJid;
};

#endif // MAINWINDOW_H