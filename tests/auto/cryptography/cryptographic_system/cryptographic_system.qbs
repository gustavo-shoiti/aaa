import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-cryptography" }
    Depends { name: "lib-deep-launcher" }

    deepTestName: "cryptographic_system"
    files: [
        "encrypt.cpp"
    ]
}
