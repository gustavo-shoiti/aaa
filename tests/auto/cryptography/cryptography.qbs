import qbs

SGBSysTestProject {
    deepTestGroupName: "cryptography"

    references: [
        "cryptographic_hash/cryptographic_hash.qbs",
        "cryptographic_system/cryptographic_system.qbs"
    ]
}
