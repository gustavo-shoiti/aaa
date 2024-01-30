#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "deep::cryptography::xml" for configuration "Debug"
set_property(TARGET deep::cryptography::xml APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(deep::cryptography::xml PROPERTIES
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libdeep-cryptography-xml.so.3.1.0"
  IMPORTED_SONAME_DEBUG "libdeep-cryptography-xml.so.3"
  )

list(APPEND _IMPORT_CHECK_TARGETS deep::cryptography::xml )
list(APPEND _IMPORT_CHECK_FILES_FOR_deep::cryptography::xml "${_IMPORT_PREFIX}/lib/libdeep-cryptography-xml.so.3.1.0" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
