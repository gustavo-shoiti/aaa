import qbs

DeepTest {
    deepTestName: "xml_tree"

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "core"
    }

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "xml"
    }

    files: [
        "element.cpp"
    ]
}
