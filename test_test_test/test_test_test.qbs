import qbs

DeepProduct {
    type: "application"

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "core"
    }

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "cryptography"
    }

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "xml"
    }

    Group {
        files: [
            "main.cpp"
        ]
    }
}
