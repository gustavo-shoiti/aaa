import qbs

Project {
    references: [
        "core/core.qbs",
        "xml/xml.qbs",
        "cryptography/cryptography.qbs",
        "launcher/launcher.qbs",
        "plugins/plugins.qbs"
    ]
}
