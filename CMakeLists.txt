cmake_minimum_required(VERSION 3.19)
project(AutoClicker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5
        REQUIRED COMPONENTS Core Gui Widgets
)

qt_standard_project_setup()

add_subdirectory(src)

