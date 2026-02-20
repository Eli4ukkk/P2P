# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "src\\CMakeFiles\\nitroshare-lite_autogen.dir\\AutogenUsed.txt"
  "src\\CMakeFiles\\nitroshare-lite_autogen.dir\\ParseCache.txt"
  "src\\core\\CMakeFiles\\core_module_autogen.dir\\AutogenUsed.txt"
  "src\\core\\CMakeFiles\\core_module_autogen.dir\\ParseCache.txt"
  "src\\core\\core_module_autogen"
  "src\\gui\\CMakeFiles\\gui_module_autogen.dir\\AutogenUsed.txt"
  "src\\gui\\CMakeFiles\\gui_module_autogen.dir\\ParseCache.txt"
  "src\\gui\\gui_module_autogen"
  "src\\network\\CMakeFiles\\network_module_autogen.dir\\AutogenUsed.txt"
  "src\\network\\CMakeFiles\\network_module_autogen.dir\\ParseCache.txt"
  "src\\network\\network_module_autogen"
  "src\\nitroshare-lite_autogen"
  "src\\protocol\\CMakeFiles\\protocol_module_autogen.dir\\AutogenUsed.txt"
  "src\\protocol\\CMakeFiles\\protocol_module_autogen.dir\\ParseCache.txt"
  "src\\protocol\\protocol_module_autogen"
  )
endif()
