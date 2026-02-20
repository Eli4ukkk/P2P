SET(CORE_SOURCES
    devicediscovery.cpp
    settings.cpp
    transfermanager.cpp
)

add_library(core_module STATIC ${CORE_SOURCES})

target_link_libraries(core_module PRIVATE
    Qt5::Network
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
)

