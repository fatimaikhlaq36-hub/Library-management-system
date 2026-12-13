# Library Management System - Qt Creator project file (qmake)
# Works with Qt 5.15 and Qt 6.x. Open this file in Qt Creator and press Run.

QT       += core gui widgets
CONFIG   += c++17
TARGET    = LibraryManagementSystem
TEMPLATE  = app

SOURCES += \
    main.cpp \
    core/BookList.cpp \
    core/MemberList.cpp \
    core/TransactionList.cpp \
    core/Library.cpp \
    gui/Widgets.cpp \
    gui/ListDiagram.cpp \
    gui/SampleData.cpp \
    gui/DashboardPage.cpp \
    gui/BooksPage.cpp \
    gui/MembersPage.cpp \
    gui/BorrowPage.cpp \
    gui/StructuresPage.cpp \
    gui/MainWindow.cpp

HEADERS += \
    core/Records.h \
    core/BookList.h \
    core/MemberList.h \
    core/TransactionList.h \
    core/Library.h \
    gui/Theme.h \
    gui/Widgets.h \
    gui/ListDiagram.h \
    gui/SampleData.h \
    gui/BasePage.h \
    gui/Pages.h \
    gui/MainWindow.h
