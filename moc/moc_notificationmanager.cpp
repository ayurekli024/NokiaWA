/****************************************************************************
** Meta object code from reading C++ file 'notificationmanager.h'
**
** Created: Wed 23. Dec 20:41:25 2026
**      by: The Qt Meta Object Compiler version 62 (Qt 4.7.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../notificationmanager.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'notificationmanager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 62
#error "This file was generated using the moc from 4.7.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_NotificationManager[] = {

 // content:
       5,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: signature, parameters, type, tag, flags
      21,   20,   20,   20, 0x05,

 // slots: signature, parameters, type, tag, flags
      66,   43,   20,   20, 0x0a,
     107,   20,   20,   20, 0x0a,
     128,   20,   20,   20, 0x0a,

       0        // eod
};

static const char qt_meta_stringdata_NotificationManager[] = {
    "NotificationManager\0\0notificationClicked()\0"
    "senderName,messageText\0"
    "showMessageNotification(QString,QString)\0"
    "clearNotifications()\0bringToForeground()\0"
};

const QMetaObject NotificationManager::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_NotificationManager,
      qt_meta_data_NotificationManager, 0 }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &NotificationManager::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *NotificationManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *NotificationManager::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NotificationManager))
        return static_cast<void*>(const_cast< NotificationManager*>(this));
    if (!strcmp(_clname, "MMdaAudioPlayerCallback"))
        return static_cast< MMdaAudioPlayerCallback*>(const_cast< NotificationManager*>(this));
    return QObject::qt_metacast(_clname);
}

int NotificationManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: notificationClicked(); break;
        case 1: showMessageNotification((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 2: clearNotifications(); break;
        case 3: bringToForeground(); break;
        default: ;
        }
        _id -= 4;
    }
    return _id;
}

// SIGNAL 0
void NotificationManager::notificationClicked()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}
QT_END_MOC_NAMESPACE
