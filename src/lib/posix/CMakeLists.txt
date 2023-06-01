include(sgbsys-library)
include(CheckCSourceCompiles)

set(DEEP_POSIX_HEADERS "access.hpp"
                       "allocation.hpp"
                       "config.h"
                       "descriptor.hpp"
                       "directory.hpp"
                       "error_code.hpp"
                       "getuid.hpp"
                       "group.hpp"
                       "memory_map.hpp"
                       "open.hpp"
                       "remove.hpp"
                       "stat.hpp"
                       "user.hpp")

set(DEEP_POSIX_PRIVATE_HEADERS "descriptor_p.hpp"
                               "group_p.hpp"
                               "open_p.hpp"
                               "user_p.hpp")

set(DEEP_POSIX_SOURCES "access.cpp"
                       "allocation.cpp"
                       "descriptor.cpp"
                       "directory.cpp"
                       "error_code.cpp"
                       "getuid.cpp"
                       "group.cpp"
                       "memory_map.cpp"
                       "open_p.cpp"
                       "remove.cpp"
                       "stat.cpp"
                       "user.cpp")

sgbsys_library_add("posix" SHARED TARGET_VAR _target HEADERS ${DEEP_POSIX_HEADERS}
                                                     PRIVATE_HEADERS ${DEEP_POSIX_PRIVATE_HEADERS}
                                                     SOURCES ${DEEP_POSIX_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)

check_c_source_compiles(
    "
    #include <sys/mman.h>

    #ifndef MAP_SHARED_VALIDATE
        #error MAP_SHARED_VALIDATE not found
    #endif

    int main() { return 0; }
    "
    HAVE_MAP_SHARED_VALIDATE)

if (HAVE_MAP_SHARED_VALIDATE)
    message(-- " Enable MAP_SHARED_VALIDATE")
    set(DEEP_POSIX_MEMORY_MAP_SHARED_VALIDATE 1)
endif()

check_c_source_compiles(
    "
    #include <sys/mman.h>

    #ifndef MAP_FIXED_NOREPLACE
        #error MAP_FIXED_NOREPLACE not found
    #endif

    int main() { return 0; }
    "
    HAVE_MAP_FIXED_NOREPLACE)

if (HAVE_MAP_FIXED_NOREPLACE)
    message(-- " Enable MAP_FIXED_NOREPLACE")
    set(DEEP_POSIX_MEMORY_MAP_FIXED_NOREEPLACE 1)
endif()

check_c_source_compiles(
    "
    #include <sys/mman.h>

    #ifndef MAP_SYNC
        #error MAP_SYNC not found
    #endif

    int main() { return 0; }
    "
    HAVE_MAP_SYNC)

if (HAVE_MAP_SYNC)
    message(-- " Enable MAP_SYNC")
    set(DEEP_POSIX_MEMORY_MAP_SYNC 1)
endif()

check_c_source_compiles(
    "
    #include <sys/mman.h>

    #ifndef MAP_32BIT
        #error MAP_32BIT not found
    #endif

    int main() { return 0; }
    "
    HAVE_MAP_32BIT)

if (HAVE_MAP_32BIT)
    message(-- " Enable MAP_32BIT")
    set(DEEP_POSIX_MEMORY_MAP_32BIT 1)
endif()

check_c_source_compiles(
    "
    #include <linux/mman.h>

    #ifndef MAP_HUGE_2MB
        #error MAP_HUGE_2MB not found
    #endif

    int main() { return 0; }
    "
    HAVE_MAP_HUGE_2MB)

if (HAVE_MAP_HUGE_2MB)
    message(-- " Enable MAP_HUGE_2MB")
    set(DEEP_POSIX_MEMORY_MAP_HUGE_2MB 1)
endif()

check_c_source_compiles(
    "
    #include <linux/mman.h>

    #ifndef MAP_HUGE_1GB
        #error MAP_HUGE_1GB not found
    #endif

    int main() { return 0; }
    "
    HAVE_MAP_HUGE_1GB)

if (HAVE_MAP_HUGE_1GB)
    message(-- " Enable MAP_HUGE_1GB")
    set(DEEP_POSIX_MEMORY_MAP_HUGE_1GB 1)
endif()

sgbsys_library_get_absolute_header_path(_mmap_input_path "${_target}" "memory_map_available.hpp.in")

sgbsys_library_get_include_directory_prefix(_mmap_output_path "${_target}")
set(_mmap_output_path "${CMAKE_CURRENT_BINARY_DIR}/${_mmap_output_path}/memory_map_available.hpp")

configure_file("${_mmap_input_path}" "${_mmap_output_path}")

sgbsys_library_add_headers("${_target}" BASE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}" FILES "${_mmap_output_path}")
