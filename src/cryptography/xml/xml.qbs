import qbs
import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-cryptography" }
    Depends { name: "lib-deep-xml" }

    name: "lib-deep-cryptography-xml"

    Export {
        Depends { name: "lib-deep-core" }
        Depends { name: "lib-deep-cryptography" }
        Depends { name: "lib-deep-xml" }
    }

    Group {
        name: "Headers"
        prefix: "../../../include/deep/"
        files: [
            // cryptography/xml/
            "cryptography/xml/config.hpp",
            "cryptography/xml/key_info.hpp",
            "cryptography/xml/object.hpp",
            "cryptography/xml/reference.hpp",
            "cryptography/xml/signature_template.hpp",
            "cryptography/xml/signed_info.hpp",
            "cryptography/xml/signer.hpp",

            // cryptography/xml/method
            "cryptography/xml/method/canonicalization.hpp",
            "cryptography/xml/method/digest.hpp",
            "cryptography/xml/method/signature.hpp",
            "cryptography/xml/method/transform.hpp",

            // cryptography/xml/result_status_code
            "cryptography/xml/result_status_code/method.hpp",
            "cryptography/xml/result_status_code/signer.hpp"
        ]
    }

    Group {
        name: "Sources"
        prefix: ""
        files: [
            // cryptography-xml
            "key_info.cpp",
            "object.cpp",
            "reference.cpp",
            "signature_template.cpp",
            "signed_info.cpp",
            "signer.cpp",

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
