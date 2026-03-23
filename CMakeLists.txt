cmake_minimum_required(VERSION 3.16)

# Project Name
project(VectorEditor VERSION 1.0 LANGUAGES CXX)

# Standard C++ settings (Assignment requires modern C++ features)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
# Find the Qt library packages
find_package(Qt6 REQUIRED COMPONENTS Widgets Gui)

# Add your source files here (e.g., main.cpp, canvas.cpp, parser.cpp)
add_executable(VectorEditor
    src/main.cpp
    src/Graphics_Object.cpp
    src/rectangle.cpp
    src/circle.cpp
    src/hexagon.cpp
    src/straightline.cpp
    src/freehand.cpp
    src/text.cpp
    src/canvas.cpp
    src/mainwindow.cpp
    src/mainwindow_toolbar.cpp
    src/mainwindow_menubar.cpp
    src/command.cpp
    src/mousepressevent.cpp
    src/mousemoveevent.cpp
    src/mousereleaseevent.cpp
    src/readfromsvg.cpp
    src/savetosvg.cpp
    src/allsetters.cpp
    src/cutcopypastedel.cpp
    src/keypress.cpp
    include/mainwindow.h
    include/canvas.h
)

# This tells C++ to look inside the "includefiles" folder for headers
target_include_directories(VectorEditor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
# Link the Qt libraries to your executable
target_link_libraries(VectorEditor PRIVATE Qt6::Widgets Qt6::Gui)