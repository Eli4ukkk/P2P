<<<<<<< HEAD
set(CORE_SOURCES
=======
SET(CORE_SOURCES
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    devicediscovery.cpp
    settings.cpp
    transfermanager.cpp
)
<<<<<<< HEAD
add_library(core_module STATIC ${CORE_SOURCES})
target_link_libraries(core_module PRIVATE Qt5::Network Qt5::Core Qt5::Widgets Qt5::Concurrent)
=======

add_library(core_module STATIC ${CORE_SOURCES})

target_link_libraries(core_module PRIVATE
    Qt5::Network
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
)

>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
