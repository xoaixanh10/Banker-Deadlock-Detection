cmake_minimum_required(VERSION 3.16)
project(BankerDeadlock LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Khung_code.cpp duoc include truc tiep boi cac file .cpp khac de giu yeu cau
# chi dung mot file .cpp cho phan khung (khong can Khung_code.h rieng).
# Danh dau HEADER_FILE_ONLY de CMake khong bien dich no thanh translation unit doc lap.
set_source_files_properties(Khung_code.cpp PROPERTIES HEADER_FILE_ONLY TRUE)

add_library(banker_core
    M5.cpp
    Khung_code.cpp
)
target_include_directories(banker_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

include(CTest)
if(BUILD_TESTING)
    add_executable(core_smoke_test tests/core_smoke_test.cpp)
    target_link_libraries(core_smoke_test PRIVATE banker_core)
    add_test(NAME core_smoke_test COMMAND core_smoke_test)

    add_executable(m5_console_runner tests/m5_runner.cpp)
    target_link_libraries(m5_console_runner PRIVATE banker_core)
    add_test(NAME m5_console_runner COMMAND m5_console_runner)

    add_executable(m5_io_test tests/m5_io_test.cpp)
    target_link_libraries(m5_io_test PRIVATE banker_core)
    add_test(NAME m5_io_test COMMAND m5_io_test)
endif()

find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets QUIET)
if(QT_FOUND)
    find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets REQUIRED)

    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTORCC ON)

    add_executable(BankerDeadlockGUI
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        Khung_code.cpp
    )
    target_link_libraries(BankerDeadlockGUI PRIVATE banker_core Qt${QT_VERSION_MAJOR}::Widgets)
else()
    message(WARNING "Qt Widgets not found: core library and tests are available, GUI target is skipped.")
endif()
