cmake_minimum_required(VERSION 3.10)

project(curses_demo C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(Curses REQUIRED)

add_executable(curses_demo
    src/main.c
    src/ui.c
)

target_include_directories(curses_demo PRIVATE
    include
    ${CURSES_INCLUDE_DIR}
)

target_link_libraries(curses_demo PRIVATE
    ${CURSES_LIBRARIES}
)
