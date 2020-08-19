#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#
enable_testing()

include(sgbsys-googletest)

add_executable("autotest.deep.cryptography-xml" "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
                                                "${CMAKE_CURRENT_SOURCE_DIR}/signature.cpp")

set_target_properties("autotest.deep.cryptography-xml" PROPERTIES OUTPUT_NAME "autotest-deep-cryptography-xml")

if(MSVC)
    target_compile_options("autotest.deep.cryptography-xml" PRIVATE "/W4" "/WX")
    target_compile_definitions("autotest.deep.cryptography-xml" PRIVATE NOMINMAX)
else()
    target_compile_options("autotest.deep.cryptography-xml" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

gtest_discover_tests("autotest.deep.cryptography-xml")

target_link_libraries("autotest.deep.cryptography-xml" gtest)

target_link_libraries("autotest.deep.cryptography-xml" deep::cryptography::xml deep::xml deep::cryptography deep::launcher deep::core)
