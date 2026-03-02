set(NETWORK_SOURCES
    fileserver.cpp
    filesender.cpp
)

add_library(network_module STATIC ${NETWORK_SOURCES})
<<<<<<< HEAD

target_link_libraries(network_module PRIVATE
    Qt5::Core
    Qt5::Network
)
=======
target_link_libraries(network_module PRIVATE 
    Qt5::Core 
    Qt5::Network
)
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
