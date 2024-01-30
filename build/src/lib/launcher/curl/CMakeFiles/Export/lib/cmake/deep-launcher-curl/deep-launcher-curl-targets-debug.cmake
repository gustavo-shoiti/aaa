#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "deep::launcher::curl" for configuration "Debug"
set_property(TARGET deep::launcher::curl APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(deep::launcher::curl PROPERTIES
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libdeep-launcher-curl.so.3.1.0"
  IMPORTED_SONAME_DEBUG "libdeep-launcher-curl.so.3"
  )

list(APPEND _IMPORT_CHECK_TARGETS deep::launcher::curl )
list(APPEND _IMPORT_CHECK_FILES_FOR_deep::launcher::curl "${_IMPORT_PREFIX}/lib/libdeep-launcher-curl.so.3.1.0" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
