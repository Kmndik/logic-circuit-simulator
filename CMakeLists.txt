cmake_minimum_required(VERSION 3.20)
project(logic-circuit-simulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_PREFIX_PATH "C:/Qt/6.5.3/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(${PROJECT_NAME}
        src/main.cpp
        src/mainwindow.cpp
        src/ui/canvas.cpp
        src/ui/componentlistwidget.cpp
        src/components/component.cpp
        src/components/pin.cpp
        src/components/wire.cpp
        src/components/gate/logic_gate.cpp
        src/components/gate/and_gate.cpp
        )

target_link_libraries(${PROJECT_NAME} PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        )

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        )