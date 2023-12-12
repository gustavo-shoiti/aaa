include(sgbsys-library)

set(DEEP_CRYPTOGRAPHY_XML_HEADERS "config.h"
                                  "key_info.hpp"
                                  "object.hpp"
                                  "reference.hpp"
                                  "result_category.hpp"
                                  "signature_template.hpp"
                                  "signed_info.hpp"
                                  "signer.hpp"

                                  # method
                                  "method/canonicalization.hpp"
                                  "method/digest.hpp"
                                  "method/signature.hpp"
                                  "method/transform.hpp")

set(DEEP_CRYPTOGRAPHY_XML_SOURCES "key_info.cpp"
                                  "object.cpp"
                                  "reference.cpp"
                                  "result_category.cpp"
                                  "signature_template.cpp"
                                  "signed_info.cpp"
                                  "signer.cpp"

                                  # method
                                  "method/canonicalization.cpp"
                                  "method/digest.cpp"
                                  "method/signature.cpp"
                                  "method/transform.cpp")

sgbsys_library_add("xml" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_CRYPTOGRAPHY_XML_HEADERS} SOURCES ${DEEP_CRYPTOGRAPHY_XML_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core deep::xml deep::cryptography)
# GCC com problemas de validação desde a versão 12.4
# https://gcc.gnu.org/bugzilla/show_bug.cgi?id=110498
sgbsys_warning_set_property("${_target}" CHECK GCC_NAME "array-bounds" PROPERTY TREAT_AS_WARNING)
