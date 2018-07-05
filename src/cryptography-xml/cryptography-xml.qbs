import qbs
import qbs.Probes

DeepLibrary {

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "cryptography"
    }

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "xml"
    }

    deepLibraryName: "cryptography-xml"

    DeepHeaderGroup {
        files: [
            // cryptography-xml/
            "cryptography-xml/key_info.hpp",
            "cryptography-xml/object.hpp",
            "cryptography-xml/reference.hpp",
            "cryptography-xml/signature_template.hpp",
            "cryptography-xml/signed_info.hpp",
            "cryptography-xml/signer.hpp",

            // cryptography-xml/detail
            "cryptography-xml/detail/config.hpp",
            "cryptography-xml/detail/value_of_attribute_in_list.hpp",

            // cryptography-xml/method
            "cryptography-xml/method/canonicalization.hpp",
            "cryptography-xml/method/digest.hpp",
            "cryptography-xml/method/signature.hpp",
            "cryptography-xml/method/transform.hpp",

            // cryptography-xml/result_status_code
            "cryptography-xml/result_status_code/method.hpp",
            "cryptography-xml/result_status_code/signer.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            // cryptography-xml
            "key_info.cpp",
            "object.cpp",
            "reference.cpp",
            "signature_template.cpp",
            "signed_info.cpp",
            "signer.cpp",

            // detail
            "detail/value_of_attribute_in_list.cpp",

            // method
            "method/canonicalization.cpp",
            "method/digest.cpp",
            "method/signature.cpp",
            "method/transform.cpp",

            // result_status_code
            "result_status_code/method.cpp",
            "result_status_code/signer.cpp"
        ]
    }
}
