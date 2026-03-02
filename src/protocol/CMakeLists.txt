set(PROTOCOL_SOURCES
    packet.cpp
    bundle.cpp
)
add_library(protocol_module STATIC ${PROTOCOL_SOURCES})
target_link_libraries(protocol_module PRIVATE Qt5::Core Qt5::Network)
