import qbs

Project {
    references: [
        "archive/archive.qbs",
        "core/core.qbs"
    ]

    AutotestRunner {
        name: "autotest-deep-base"
    }
}
