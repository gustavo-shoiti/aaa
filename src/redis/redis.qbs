import qbs

DeepLibrary {
    deepLibraryName: "redis"

    DeepLibraryDependency {
        moduleName: "base"
        libraryName: "core"
    }

    Depends {
        name: "deep.redis"
    }

    DeepHeaderGroup {
        files: [

            // redis/detail
            "redis/detail/config.hpp"

        ]
    }

    DeepSourceGroup {
        files: [

        ]
    }

}
