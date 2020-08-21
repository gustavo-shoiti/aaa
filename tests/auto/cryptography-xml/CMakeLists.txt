include(sgbsys-autotest)

sgbsys_autotest_add("deep_cryptography_xml" TARGET_VAR _target SOURCES "main.cpp"
                                                                       "signature.cpp")

target_link_libraries("${_target}" deep::cryptography::xml deep::xml deep::cryptography deep::launcher deep::core)
