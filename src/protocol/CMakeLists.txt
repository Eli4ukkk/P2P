set(PROTOCOL_SOURCES
    packet.cpp
    bundle.cpp
)
<<<<<<< HEAD
add_library(protocol_module STATIC ${PROTOCOL_SOURCES})
target_link_libraries(protocol_module PRIVATE Qt5::Core Qt5::Network)
=======

add_library(protocol_module STATIC ${PROTOCOL_SOURCES})
target_link_libraries(protocol_module PRIVATE Qt5::Core Qt5::Network)
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
