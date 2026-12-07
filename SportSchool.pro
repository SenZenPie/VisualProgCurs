QT += quick quickcontrols2

CONFIG += c++20

TARGET = SportSchool
TEMPLATE = app

INCLUDEPATH += $$PWD/headers

HEADERS += \
    headers/Entities.h \
    headers/Patterns.h \
    headers/Managers.h \
    headers/Models.h \
    headers/AppController.h

SOURCES += \
    sources/main.cpp \
    sources/Entities.cpp \
    sources/Patterns.cpp \
    sources/Managers.cpp \
    sources/Models.cpp \
    sources/AppController.cpp

RESOURCES += qml.qrc

DISTFILES += \
    qml/main.qml \
    qml/LoginScreen.qml \
    qml/AdminView.qml \
    qml/TrainerView.qml \
    qml/StudentView.qml \
    qml/ReportPanel.qml
