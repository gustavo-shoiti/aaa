import qbs

SGBSysTestProject {
    deepTestGroupName: "cryptography"
    condition: !qbs.targetOS.contains("windows")

    references: [
        "cryptographic_hash/cryptographic_hash.qbs",
        "cryptographic_system/cryptographic_system.qbs"
    ]
}
