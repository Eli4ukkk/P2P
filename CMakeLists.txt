cmake_minimum_required(VERSION 3.5)
project(P2P VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 加入 Concurrent 支持多线程发送
find_package(Qt5 REQUIRED COMPONENTS Core Network Widgets Concurrent)

add_subdirectory(src)
