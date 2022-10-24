include(sgbsys-executable)
include(sgbsys-warning)

find_package(OpenSSL REQUIRED)

sgbsys_executable_add(x509-parser DONT_INSTALL TARGET_VAR _target SOURCES "x509-parser.cpp")

target_link_libraries("${_target}" PRIVATE deep::core)
target_link_libraries("${_target}" PRIVATE deep::cryptography)
target_link_libraries("${_target}" PRIVATE deep::launcher)
target_link_libraries("${_target}" PRIVATE deep::launcher::openssl)
target_link_libraries("${_target}" PRIVATE OpenSSL::SSL OpenSSL::Crypto)
target_include_directories("${_target}" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
