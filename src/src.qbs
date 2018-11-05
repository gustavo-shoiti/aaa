import qbs

Project {
    references: [
        "archive/archive.qbs",
        "core/core.qbs",
        "launcher/launcher.qbs",
        "launcher/curl/curl.qbs",
        "launcher/openssl/openssl.qbs"
        //"xml/xml.qbs",
        //"cryptography/cryptography.qbs",
        //"cryptography-xml/cryptography-xml.qbs",
    ]
}
