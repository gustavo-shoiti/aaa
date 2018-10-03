import qbs

Project {
    references: [
        "archive/archive.qbs",
        "core/core.qbs",
        "cryptography/cryptography.qbs",
        "cryptography-xml/cryptography-xml.qbs",
        "json/json.qbs",
        "xml/xml.qbs"
    ]

    AutotestRunner {
        name: "autotest-deep-base"
    }
}
