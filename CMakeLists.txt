cmake_minimum_required(VERSION 3.19)
project(AutoClicker
        LANGUAGES CXX VERSION 1.0.0
        DESCRIPTION "A simple autoclicker made by blu3ci"
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.5
        REQUIRED COMPONENTS Core Gui Widgets
)

qt_standard_project_setup()

find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
if (CLANG_TIDY_EXE)
    set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
endif ()

add_subdirectory(src)
