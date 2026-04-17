cmake_minimum_required(VERSION 3.16)
project(SortingVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Strict warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-parameter)
endif()

# Find SFML — requires SFML 2.x installed on the system
find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

add_executable(sort_viz main.cpp)

target_include_directories(sort_viz PRIVATE ${CMAKE_SOURCE_DIR})

target_link_libraries(sort_viz
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

# On Linux, link math and threading libraries
if(UNIX AND NOT APPLE)
    target_link_libraries(sort_viz m pthread)
endif()