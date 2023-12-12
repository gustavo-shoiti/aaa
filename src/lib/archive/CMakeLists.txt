include(sgbsys-library)

find_package(LibArchive REQUIRED)

set(DEEP_ARCHIVE_HEADERS "config.h"
                         "entry.hpp"
                         "error.hpp"
                         "filter.hpp"
                         "format.hpp"
                         "io_device.hpp"
                         "writer.hpp"

                         # detail
                         "detail/helper.hpp")

set(DEEP_ARCHIVE_SOURCES "entry.cpp"
                         "error.cpp"
                         "io_device.cpp"
                         "writer.cpp")

sgbsys_library_add("archive" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_ARCHIVE_HEADERS} SOURCES ${DEEP_ARCHIVE_SOURCES})

target_include_directories("${_target}" PRIVATE ${LibArchive_INCLUDE_DIRS})
target_link_libraries("${_target}" PUBLIC deep::core
                                   PRIVATE ${LibArchive_LIBRARIES})
