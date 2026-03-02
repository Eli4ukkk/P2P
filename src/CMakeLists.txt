include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/common
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
    ${CMAKE_CURRENT_SOURCE_DIR}/network
    ${CMAKE_CURRENT_SOURCE_DIR}/protocol
)

add_subdirectory(protocol)
add_subdirectory(network)
add_subdirectory(core)
add_subdirectory(gui)

add_executable(p2p main.cpp)

target_link_libraries(p2p PRIVATE
    gui_module
    core_module
    network_module
    protocol_module
    Qt5::Network
    Qt5::Core
    Qt5::Widgets
    Qt5::Concurrent
)
