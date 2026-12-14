cmake_minimum_required(VERSION 3.20)
project(vision LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED)


add_executable(vision main.cpp)
target_link_libraries(vision PRIVATE ${OpenCV_LIBS})