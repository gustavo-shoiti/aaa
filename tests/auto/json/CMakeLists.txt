include(sgbsys-autotest)

sgbsys_autotest_add("deep_json" TARGET_VAR _target SOURCES "main.cpp"
                                                           "array.cpp"
                                                           "load.cpp"
                                                           "object.cpp")

target_link_libraries("${_target}" deep::json deep::core)
