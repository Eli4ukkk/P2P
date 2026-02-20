set(GUI_SOURCES
    trayicon.cpp
    transferwindow.cpp
)

add_library(gui_module STATIC ${GUI_SOURCES})

target_link_libraries(gui_module PRIVATE Qt5::Core Qt5::Network Qt5::Widgets)