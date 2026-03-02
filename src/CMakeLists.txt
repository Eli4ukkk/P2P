<<<<<<< HEAD
=======
# 1.声明路径
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/common
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
    ${CMAKE_CURRENT_SOURCE_DIR}/network
    ${CMAKE_CURRENT_SOURCE_DIR}/protocol
)

<<<<<<< HEAD
add_subdirectory(protocol)
add_subdirectory(network)
add_subdirectory(core)
add_subdirectory(gui)

add_executable(p2p main.cpp)

target_link_libraries(p2p PRIVATE
=======
# 2.到相应目录下寻找CMake(注意依赖关系决定了顺序)
add_subdirectory(protocol)
add_subdirectory(network)
add_subdirectory(core)
add_subdirectory(gui) #没有代码的先注释掉

# 3.添加可执行文件
add_executable(nitroshare-lite main.cpp)

# 4.把 静态模块,库 链接到 主程序
target_link_libraries(nitroshare-lite PRIVATE
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    gui_module
    core_module
    network_module
    protocol_module
    Qt5::Network
    Qt5::Core
    Qt5::Widgets
<<<<<<< HEAD
    Qt5::Concurrent
=======
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
)
