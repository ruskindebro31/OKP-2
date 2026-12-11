QT += widgets testlib

CONFIG += c++17 console testcase
CONFIG -= app_bundle

TEMPLATE = app
TARGET = tst_objecttree

INCLUDEPATH += ..

SOURCES += \
    tst_objecttree.cpp \
    ../mainwindow.cpp \
    ../objecttree.cpp

HEADERS += \
    ../mainwindow.h \
    ../widgets.h \
    ../objecttree.h
