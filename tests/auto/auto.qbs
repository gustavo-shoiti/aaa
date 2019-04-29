import qbs

Project {
    references: [
        //"archive/archive.qbs",
        //"core/core.qbs",
        //"cryptography/cryptography.qbs",
        //"cryptography-xml/cryptography-xml.qbs",
        //"json/json.qbs",
        //"log/log.qbs",
        //"xml/xml.qbs"
    ]

    SGBSysAutotestRunner {
        name: "deep-base-autotest-runner"
    }
}
