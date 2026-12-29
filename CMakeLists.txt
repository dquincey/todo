cmake_minimum_required(VERSION 3.23)
project(todo VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(todo src/calendar.cpp src/time.cpp src/editor.cpp src/menu.cpp src/state.hpp src/main.cpp src/draw.cpp src/todo.hpp src/files.cpp src/list.cpp src/termbox2.h src/json.hpp)
