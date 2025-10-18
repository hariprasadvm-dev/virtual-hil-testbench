# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\virtual_hil_gui_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\virtual_hil_gui_autogen.dir\\ParseCache.txt"
  "virtual_hil_gui_autogen"
  )
endif()
