#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "deep::archive" for configuration "Debug"
set_property(TARGET deep::archive APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(deep::archive PROPERTIES
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libdeep-archive.so.3.1.0"
  IMPORTED_SONAME_DEBUG "libdeep-archive.so.3"
  )

list(APPEND _IMPORT_CHECK_TARGETS deep::archive )
list(APPEND _IMPORT_CHECK_FILES_FOR_deep::archive "${_IMPORT_PREFIX}/lib/libdeep-archive.so.3.1.0" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
