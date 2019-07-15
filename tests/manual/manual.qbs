import qbs

Project {
    condition: !qbs.targetOS.contains("windows")

    references: [
        "rs-out-of-memory/rs-out-of-memory.qbs"
    ]
}
