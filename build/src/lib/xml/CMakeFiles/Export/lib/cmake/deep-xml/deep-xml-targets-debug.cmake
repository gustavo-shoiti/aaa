#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "deep::xml" for configuration "Debug"
set_property(TARGET deep::xml APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(deep::xml PROPERTIES
  IMPORTED_LINK_DEPENDENT_LIBRARIES_DEBUG "deep::launcher::libxml2"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libdeep-xml.so.3.1.0"
  IMPORTED_SONAME_DEBUG "libdeep-xml.so.3"
  )

list(APPEND _IMPORT_CHECK_TARGETS deep::xml )
list(APPEND _IMPORT_CHECK_FILES_FOR_deep::xml "${_IMPORT_PREFIX}/lib/libdeep-xml.so.3.1.0" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
