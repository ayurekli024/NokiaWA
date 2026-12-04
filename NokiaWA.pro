TEMPLATE = app
TARGET = nokiawa

QT += core gui declarative network

SOURCES += \
    main.cpp \
    wabridge.cpp

HEADERS += \
    wabridge.h

symbian {
    TARGET.UID3 = 0xE847291A
    TARGET.CAPABILITY = NetworkServices ReadUserData WriteUserData
    TARGET.EPOCSTACKSIZE = 0x14000
    TARGET.EPOCHEAPSIZE = 0x020000 0x800000

    ICON = nokiawa_icon.svg
    VERSION = 1.2.0
}
