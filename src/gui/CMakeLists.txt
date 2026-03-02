set(GUI_SOURCES
    trayicon.cpp
    transferwindow.cpp
<<<<<<< HEAD
    settingsdialog.cpp
=======
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
)

add_library(gui_module STATIC ${GUI_SOURCES})

<<<<<<< HEAD
target_link_libraries(gui_module PRIVATE
    Qt5::Core
    Qt5::Network
    Qt5::Widgets
    protocol_module
)
=======
target_link_libraries(gui_module PRIVATE Qt5::Core Qt5::Network Qt5::Widgets)
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
