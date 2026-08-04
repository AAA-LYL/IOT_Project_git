QT       += core gui charts sql
QT       +=multimedia multimediawidgets
QT       +=network
QT       +=mqtt
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    camers.cpp \
    controlpanel.cpp \
    customsqltablemodel.cpp \
    i2c_val.cpp \
    image_http.cpp \
    local_controlpanel.cpp \
    main.cpp \
    mainwindow.cpp \
    q_sqlite.cpp \
    s_elect.cpp \
    setdata.cpp \
    table.cpp \
    warning.cpp \
    warning_queue.cpp

HEADERS += \
    camers.h \
    controlpanel.h \
    customsqltablemodel.h \
    i2c_val.h \
    image_http.h \
    local_controlpanel.h \
    mainwindow.h \
    q_sqlite.h \
    s_elect.h \
    setdata.h \
    table.h \
    warning.h \
    warning_queue.h

FORMS += \
    controlpanel.ui \
    mainwindow.ui \
    q_sqlite.ui \
    s_elect.ui \
    setdata.ui \
    warning.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


#unix:!macx: LIBS += -L$$PWD/lib/ -lQt5Mqtt

#INCLUDEPATH += $$PWD/include
#DEPENDPATH += $$PWD/include
