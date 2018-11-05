import qbs

Project {
    references: [
        "archive/archive.qbs",
        "core/core.qbs",
        "launcher/launcher.qbs",
        "launcher/curl/curl.qbs",
        "launcher/libxml2/libxml2.qbs",
        "launcher/openssl/openssl.qbs",
        "network/network.qbs",
        "xml/xml.qbs"
        //"cryptography/cryptography.qbs",
        //"cryptography-xml/cryptography-xml.qbs",
    ]
}
