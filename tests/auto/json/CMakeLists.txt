#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#
enable_testing()

include(sgbsys-googletest)

add_executable("autotest.deep.json" "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/array.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/boolean.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/document.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/number.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/object.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/string.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/value.cpp")

set_target_properties("autotest.deep.json" PROPERTIES OUTPUT_NAME "autotest-deep-json")

if(MSVC)
    target_compile_definitions("autotest.deep.json" PRIVATE NOMINMAX)
endif()

gtest_discover_tests("autotest.deep.json")

target_link_libraries("autotest.deep.json" gtest)

target_link_libraries("autotest.deep.json" deep::json deep::core)
