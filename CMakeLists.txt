cmake_minimum_required(VERSION 3.15)

project(MyProject LANGUAGES CXX)

find_package(SDL2 REQUIRED CONFIG)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_custom_target(render
    COMMAND my_app > ${CMAKE_BINARY_DIR}/image.ppm
    DEPENDS my_app
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Rendering image.ppm"
)

add_executable(my_app main.cpp)

target_compile_options(my_app PRIVATE -O3 -march=native)

target_link_libraries(my_app PRIVATE SDL2::SDL2 SDL2::SDL2main)