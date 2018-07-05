import qbs
import qbs.Probes

DeepLibrary {

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "cryptography"
    }

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "xml"
    }

    deepLibraryName: "cryptography-xml"

    DeepHeaderGroup {
        files: [
            // cryptography-xml/detail
            "cryptography-xml/detail/config.hpp",
        ]
    }

    DeepSourceGroup {
        files: [

        ]
    }
}
