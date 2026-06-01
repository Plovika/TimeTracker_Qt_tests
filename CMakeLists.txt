cmake_minimum_required(VERSION 3.20)
project(TimeTrackerQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_SCENARIOS "Build mini scenario programs" ON)

find_package(Qt6 COMPONENTS Core Gui Widgets PrintSupport QUIET)
if (Qt6_FOUND)
    set(QT_PACKAGE Qt6)
else()
    find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets PrintSupport)
    set(QT_PACKAGE Qt5)
endif()

add_library(timetracker_core
    src/Task.cpp
    src/TaskManager.cpp
    src/Statistics.cpp
    src/Reports.cpp
    src/AppFacade.cpp
    src/AuthManager.cpp
)

target_include_directories(timetracker_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(timetracker_core PUBLIC
    ${QT_PACKAGE}::Core
    ${QT_PACKAGE}::Gui
    ${QT_PACKAGE}::PrintSupport
)

add_executable(TimeTrackerCli
    src/cli_main.cpp
)

target_include_directories(TimeTrackerCli PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(TimeTrackerCli PRIVATE
    timetracker_core
    ${QT_PACKAGE}::Core
)

add_executable(TimeTrackerQt
    src/main.cpp
    src/MainWindow.cpp
    src/LoginDialog.cpp
    include/MainWindow.h
    include/LoginDialog.h
)

target_include_directories(TimeTrackerQt PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(TimeTrackerQt PRIVATE
    timetracker_core
    ${QT_PACKAGE}::Widgets
)

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if (BUILD_SCENARIOS)
    add_subdirectory(scenarios)
endif()
