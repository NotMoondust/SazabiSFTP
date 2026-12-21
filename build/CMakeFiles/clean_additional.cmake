# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles/SazabiSFTP_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/SazabiSFTP_autogen.dir/ParseCache.txt"
  "SazabiSFTP_autogen"
  )
endif()
