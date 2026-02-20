cmake_minimum_required(VERSION 3.5)
project(NitroShare-Lite VERSION 0.2.0 LANGUAGES CXX)

# 1.设置编译
SET(CMAKE_CXX_STANDARD 11)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2.Qt自动化工具
SET(CMAKE_AUTOMOC ON)
SET(CMAKE_AUTORCC ON)
SET(CMAKE_AUTOUIC ON)

# 3.找包
find_package(Qt5 REQUIRED COMPONENTS Core Network Widgets) 

# 4.进入src目录寻找CMake
add_subdirectory(src)
 
