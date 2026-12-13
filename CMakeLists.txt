cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Uses Qt 6 if installed, otherwise Qt 5
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(SOURCES
    main.cpp
    core/BookList.cpp core/MemberList.cpp core/TransactionList.cpp core/Library.cpp
    gui/Widgets.cpp gui/ListDiagram.cpp gui/SampleData.cpp
    gui/DashboardPage.cpp gui/BooksPage.cpp gui/MembersPage.cpp
    gui/BorrowPage.cpp gui/StructuresPage.cpp gui/MainWindow.cpp
)
set(HEADERS
    core/Records.h core/BookList.h core/MemberList.h core/TransactionList.h core/Library.h
    gui/Theme.h gui/Widgets.h gui/ListDiagram.h gui/SampleData.h
    gui/BasePage.h gui/Pages.h gui/MainWindow.h
)

add_executable(LibraryManagementSystem WIN32 MACOSX_BUNDLE ${SOURCES} ${HEADERS})
target_link_libraries(LibraryManagementSystem PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Console tests for the linked lists (no Qt needed)
add_executable(test_lists tests/test_lists.cpp
    core/BookList.cpp core/MemberList.cpp core/TransactionList.cpp core/Library.cpp)
target_include_directories(test_lists PRIVATE core)
