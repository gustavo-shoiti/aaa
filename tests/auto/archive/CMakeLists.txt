include(sgbsys-autotest)

sgbsys_autotest_add("deep_archive" TARGET_VAR _target SOURCES "main.cpp"
                                                              "writer.cpp")

target_link_libraries("${_target}" deep::archive)
