set(NETWORK_SOURCES
    fileserver.cpp
    filesender.cpp
)

add_library(network_module STATIC ${NETWORK_SOURCES})

target_link_libraries(network_module PRIVATE
    Qt5::Core
    Qt5::Network
)
