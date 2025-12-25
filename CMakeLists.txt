cmake_minimum_required(VERSION 4.0)
project(fractal)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt5 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

qt5_add_resources(SHADERS src/app/shaders/shaders.qrc)

add_executable(fractal src/app/main.cpp
        src/app/Window.cpp
        src/app/Window.h
        src/app/base/GLWidget.cpp
        src/app/base/GLWidget.h
        ${SHADERS}
)

target_link_libraries(fractal
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
)

