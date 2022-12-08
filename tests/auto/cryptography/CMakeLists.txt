include(sgbsys-autotest)

sgbsys_autotest_add("deep_cryptography" TARGET_VAR _target SOURCES "main.cpp"
                                                                   "cipher.cpp"
                                                                   "cryptographic_hash.cpp"
                                                                   "cryptographic_system.cpp"
                                                                   "hmac.cpp")

target_link_libraries("${_target}" deep::cryptography deep::launcher deep::core)
