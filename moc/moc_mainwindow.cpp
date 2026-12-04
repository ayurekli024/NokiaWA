/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created: Tue 1. Dec 20:23:12 2026
**      by: The Qt Meta Object Compiler version 62 (Qt 4.7.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../mainwindow.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 62
#error "This file was generated using the moc from 4.7.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_NokiaWAWindow[] = {

 // content:
       5,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: signature, parameters, type, tag, flags
      15,   14,   14,   14, 0x0a,
      27,   14,   14,   14, 0x0a,
      42,   14,   14,   14, 0x0a,
      61,   56,   14,   14, 0x0a,
      93,   14,   14,   14, 0x0a,
     119,  114,   14,   14, 0x0a,
     142,  114,   14,   14, 0x0a,
     168,  114,   14,   14, 0x0a,
     197,  194,   14,   14, 0x0a,

       0        // eod
};

static const char qt_meta_stringdata_NokiaWAWindow[] = {
    "NokiaWAWindow\0\0showChats()\0showStatuses()\0"
    "refreshData()\0item\0onItemClicked(QListWidgetItem*)\0"
    "sendCurrentMessage()\0json\0"
    "onChatsLoaded(QString)\0onMessagesLoaded(QString)\0"
    "onStatusesLoaded(QString)\0ok\0"
    "onMessageSent(bool)\0"
};

const QMetaObject NokiaWAWindow::staticMetaObject = {
    { &QMainWindow::staticMetaObject, qt_meta_stringdata_NokiaWAWindow,
      qt_meta_data_NokiaWAWindow, 0 }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &NokiaWAWindow::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *NokiaWAWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *NokiaWAWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_NokiaWAWindow))
        return static_cast<void*>(const_cast< NokiaWAWindow*>(this));
    return QMainWindow::qt_metacast(_clname);
}

int NokiaWAWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: showChats(); break;
        case 1: showStatuses(); break;
        case 2: refreshData(); break;
        case 3: onItemClicked((*reinterpret_cast< QListWidgetItem*(*)>(_a[1]))); break;
        case 4: sendCurrentMessage(); break;
        case 5: onChatsLoaded((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 6: onMessagesLoaded((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 7: onStatusesLoaded((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 8: onMessageSent((*reinterpret_cast< bool(*)>(_a[1]))); break;
        default: ;
        }
        _id -= 9;
    }
    return _id;
}
QT_END_MOC_NAMESPACE
