include(sgbsys-library)

if(WIN32)
    find_package(openssl MODULE REQUIRED)
else()
    find_package(OpenSSL REQUIRED)
endif()

set(DEEP_LAUNCHER_OPENSSL_HEADERS "config.h"
                                  "functions.hpp"
                                  "library_specification.hpp"

                                  # detail
                                  "detail/functions_impl.hpp")

set(DEEP_LAUNCHER_OPENSSL_SOURCES "functions.cpp"
                                  "library_specification.cpp")

sgbsys_library_add("openssl" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_LAUNCHER_OPENSSL_HEADERS} SOURCES ${DEEP_LAUNCHER_OPENSSL_SOURCES})

if(WIN32)
    if(BUILD_STATIC_LIBS)
        target_link_libraries("${_target}" PUBLIC deep::core deep::launcher openssl::sslstatic openssl::cryptostatic)
    else()
        target_link_libraries("${_target}" PUBLIC deep::core deep::launcher openssl::ssl openssl::crypto)
    endif()
else()
    target_link_libraries("${_target}" PUBLIC deep::core deep::launcher OpenSSL::SSL OpenSSL::Crypto)
endif()
