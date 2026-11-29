cmake_minimum_required(VERSION 3.18.1)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
project(Pomodoro VERSION 0.0.1)

add_executable(${PROJECT_NAME} src/main.cpp)