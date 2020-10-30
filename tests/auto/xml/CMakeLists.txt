include(sgbsys-autotest)

sgbsys_autotest_add("deep_xml" TARGET_VAR _target SOURCES "main.cpp"
                                                          "element.cpp")

target_link_libraries("${_target}" deep::xml deep::launcher deep::core)
