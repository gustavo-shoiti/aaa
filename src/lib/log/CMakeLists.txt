include(sgbsys-library)

find_package(PkgConfig REQUIRED)

if("${CMAKE_VERSION}" VERSION_LESS "3.6")
    pkg_check_modules(systemd REQUIRED "libsystemd")

    add_library("PkgConfig::systemd" INTERFACE IMPORTED)

    if(systemd_INCLUDE_DIRS)
        set_property(TARGET PkgConfig::systemd PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${systemd_INCLUDE_DIRS}")
    endif()

    if(systemd_LIBRARIES)
        set_property(TARGET PkgConfig::systemd PROPERTY INTERFACE_LINK_LIBRARIES "${systemd_LIBRARIES}")
    endif()

    if(systemd_LDFLAGS_OTHER)
        set_property(TARGET PkgConfig::systemd PROPERTY INTERFACE_LINK_OPTIONS "${systemd_LDFLAGS_OTHER}")
    endif()

    if(systemd_CFLAGS_OTHER)
        set_property(TARGET PkgConfig::systemd PROPERTY INTERFACE_COMPILE_OPTIONS "${systemd_CFLAGS_OTHER}")
    endif()
else()
    pkg_check_modules(systemd REQUIRED IMPORTED_TARGET "libsystemd")
endif()

set(DEEP_JSON_HEADERS "category.hpp"
                      "config.h"
                      "initialization.hpp"
                      "status_code.hpp"
                      "writer.hpp"

                      # detail
                      "detail/backend.hpp"
                      "detail/configuration.hpp"
                      "detail/console.hpp"
                      "detail/journal.hpp"
                      "detail/syslog.hpp")

set(DEEP_JSON_SOURCES "category.cpp"
                      "initialization.cpp"
                      "status_code.cpp"
                      "writer.cpp"

                      # detail
                      "detail/backend.cpp"
                      "detail/configuration.cpp"
                      "detail/console.cpp"
                      "detail/journal.cpp"
                      "detail/syslog.cpp")

sgbsys_library_add("log" SHARED TARGET_VAR _target HEADERS ${DEEP_JSON_HEADERS} SOURCES ${DEEP_JSON_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)
target_link_libraries("${_target}" PRIVATE PkgConfig::systemd)
