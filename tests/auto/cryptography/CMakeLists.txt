#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#
enable_testing()

include(sgbsys-googletest)

add_executable("autotest.deep.cryptography" "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
                                            "${CMAKE_CURRENT_SOURCE_DIR}/cryptographic_hash.cpp"
                                            "${CMAKE_CURRENT_SOURCE_DIR}/cryptographic_system.cpp")

set_target_properties("autotest.deep.cryptography" PROPERTIES OUTPUT_NAME "autotest-deep-cryptography")

if(MSVC)
    target_compile_options("autotest.deep.cryptography" PRIVATE "/W4" "/WX")
    target_compile_definitions("autotest.deep.cryptography" PRIVATE NOMINMAX)
else()
    target_compile_options("autotest.deep.cryptography" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

gtest_discover_tests("autotest.deep.cryptography")

target_link_libraries("autotest.deep.cryptography" gtest)

target_link_libraries("autotest.deep.cryptography" deep::cryptography deep::launcher deep::core)
