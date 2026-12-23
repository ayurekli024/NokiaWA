/****************************************************************************
** Meta object code from reading C++ file 'wabridge.h'
**
** Created: Wed 23. Dec 20:15:32 2026
**      by: The Qt Meta Object Compiler version 62 (Qt 4.7.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../wabridge.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'wabridge.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 62
#error "This file was generated using the moc from 4.7.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_WABridge[] = {

 // content:
       5,       // revision
       0,       // classname
       0,    0, // classinfo
      17,   14, // methods
       2,   99, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       7,       // signalCount

 // signals: signature, parameters, type, tag, flags
      10,    9,    9,    9, 0x05,
      29,    9,    9,    9, 0x05,
      59,   48,    9,    9, 0x05,
      82,   48,    9,    9, 0x05,
     108,   48,    9,    9, 0x05,
     142,  134,    9,    9, 0x05,
     172,  160,    9,    9, 0x05,

 // slots: signature, parameters, type, tag, flags
     207,    9,    9,    9, 0x0a,
     225,    9,    9,    9, 0x0a,
     242,  238,    9,    9, 0x0a,
     265,    9,    9,    9, 0x0a,
     290,  281,    9,    9, 0x0a,
     332,  319,    9,    9, 0x0a,
     356,    9,    9,    9, 0x08,
     371,    9,    9,    9, 0x08,
     389,    9,    9,    9, 0x08,
     407,    9,    9,    9, 0x08,

 // properties: name, type, flags
     429,  421, 0x0a495103,
     439,  421, 0x0a495001,

 // properties: notify_signal_id
       0,
       1,

       0        // eod
};

static const char qt_meta_stringdata_WABridge[] = {
    "WABridge\0\0serverUrlChanged()\0"
    "accessKeyChanged()\0jsonString\0"
    "chatsReceived(QString)\0messagesReceived(QString)\0"
    "statusesReceived(QString)\0success\0"
    "messageSent(bool)\0sender,text\0"
    "newMessageArrived(QString,QString)\0"
    "reloadAccessKey()\0fetchChats()\0jid\0"
    "fetchMessages(QString)\0fetchStatuses()\0"
    "jid,text\0sendMessage(QString,QString)\0"
    "inBackground\0setBackgroundMode(bool)\0"
    "onChatsReply()\0onMessagesReply()\0"
    "onStatusesReply()\0onSendReply()\0QString\0"
    "serverUrl\0accessKey\0"
};

const QMetaObject WABridge::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_WABridge,
      qt_meta_data_WABridge, 0 }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &WABridge::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *WABridge::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *WABridge::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WABridge))
        return static_cast<void*>(const_cast< WABridge*>(this));
    return QObject::qt_metacast(_clname);
}

int WABridge::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: serverUrlChanged(); break;
        case 1: accessKeyChanged(); break;
        case 2: chatsReceived((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 3: messagesReceived((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 4: statusesReceived((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 5: messageSent((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 6: newMessageArrived((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 7: reloadAccessKey(); break;
        case 8: fetchChats(); break;
        case 9: fetchMessages((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 10: fetchStatuses(); break;
        case 11: sendMessage((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 12: setBackgroundMode((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 13: onChatsReply(); break;
        case 14: onMessagesReply(); break;
        case 15: onStatusesReply(); break;
        case 16: onSendReply(); break;
        default: ;
        }
        _id -= 17;
    }
#ifndef QT_NO_PROPERTIES
      else if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = serverUrl(); break;
        case 1: *reinterpret_cast< QString*>(_v) = accessKey(); break;
        }
        _id -= 2;
    } else if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: setServerUrl(*reinterpret_cast< QString*>(_v)); break;
        }
        _id -= 2;
    } else if (_c == QMetaObject::ResetProperty) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 2;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 2;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void WABridge::serverUrlChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// SIGNAL 1
void WABridge::accessKeyChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// SIGNAL 2
void WABridge::chatsReceived(const QString & _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void WABridge::messagesReceived(const QString & _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void WABridge::statusesReceived(const QString & _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void WABridge::messageSent(bool _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void WABridge::newMessageArrived(const QString & _t1, const QString & _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}
QT_END_MOC_NAMESPACE
