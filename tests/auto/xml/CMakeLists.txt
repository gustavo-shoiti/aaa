#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#
enable_testing()

include(sgbsys-googletest)

add_executable("autotest.deep.xml" "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
                                   "${CMAKE_CURRENT_SOURCE_DIR}/element.cpp")

set_target_properties("autotest.deep.xml" PROPERTIES OUTPUT_NAME "autotest-deep-xml")

if(MSVC)
    target_compile_options("autotest.deep.xml" PRIVATE "/W4" "/WX")
    target_compile_definitions("autotest.deep.xml" PRIVATE NOMINMAX)
else()
    target_compile_options("autotest.deep.xml" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

gtest_discover_tests("autotest.deep.xml")

target_link_libraries("autotest.deep.xml" gtest)

target_link_libraries("autotest.deep.xml" deep::xml deep::launcher deep::core)
