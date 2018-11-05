import qbs

Project {
    references: [
        "core/core.qbs"
    ]

    AutotestRunner {
        name: "autotest-deep-base"
    }
}
