#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#
enable_testing()

include(sgbsys-googletest)

add_executable("autotest.deep.archive" "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
                                       "${CMAKE_CURRENT_SOURCE_DIR}/writer.cpp")

set_target_properties("autotest.deep.archive" PROPERTIES OUTPUT_NAME "autotest-deep-archive")

if(MSVC)
    target_compile_options("autotest.deep.archive" PRIVATE "/W4" "/WX")
    target_compile_definitions("autotest.deep.archive" PRIVATE NOMINMAX)
else()
    target_compile_options("autotest.deep.archive" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

gtest_discover_tests("autotest.deep.archive")

target_link_libraries("autotest.deep.archive" gtest)

target_link_libraries("autotest.deep.archive" deep::archive)
