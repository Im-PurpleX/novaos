cmake_minimum_required(VERSION 3.16)

project(NovaOS VERSION 0.1.0 LANGUAGES CXX)

# Set C++20 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find Qt6 packages
find_package(Qt6 REQUIRED COMPONENTS Widgets Gui Core)

# Add executable
add_executable(NovaOS
    src/main.cpp
    src/desktopshell.cpp
    src/desktopshell.h
    src/windowmanager.cpp
    src/windowmanager.h
    src/taskbar.cpp
    src/taskbar.h
    src/startmenu.cpp
    src/startmenu.h
)

# Link Qt libraries
target_link_libraries(NovaOS PRIVATE Qt6::Widgets Qt6::Gui Qt6::Core)

# Set properties for Windows
if(WIN32)
    set_target_properties(NovaOS PROPERTIES
        WIN32_EXECUTABLE TRUE
        MACOSX_BUNDLE FALSE
    )
endif()