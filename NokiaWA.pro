TEMPLATE = app
TARGET = nokiawa

QT += core gui declarative network svg

SOURCES += main.cpp \
           wabridge.cpp \
           notificationmanager.cpp

HEADERS += wabridge.h \
           notificationmanager.h

symbian {
    TARGET.UID3 = 0xE847291A
    TARGET.CAPABILITY = NetworkServices ReadUserData WriteUserData SwEvent WriteDeviceData
    LIBS += -lavkon -leikcore -lcone -lws32 -lapgrfx -lapparc -laknnotify -lrandom -lmediaclientaudio
    MMP_RULES += "STATICLIBRARY piglerapi_sym.lib"
    TARGET.EPOCSTACKSIZE = 0x14000
    TARGET.EPOCHEAPSIZE = 0x020000 0x800000

    ICON = nokiawa_icon.svg
    VERSION = 1.3.0
}
