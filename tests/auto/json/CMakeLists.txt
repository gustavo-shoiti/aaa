#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#
enable_testing()

include(sgbsys-googletest)

add_executable("autotest.deep.json" "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/array.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/load.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/object.cpp")

set_target_properties("autotest.deep.json" PROPERTIES OUTPUT_NAME "autotest-deep-json")

if(MSVC)
    target_compile_options("autotest.deep.json" PRIVATE "/W4" "/WX")
    target_compile_definitions("autotest.deep.json" PRIVATE NOMINMAX)
else()
    target_compile_options("autotest.deep.json" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

gtest_discover_tests("autotest.deep.json")

target_link_libraries("autotest.deep.json" gtest)

target_link_libraries("autotest.deep.json" deep::json deep::core)
