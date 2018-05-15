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

            // redis
            "redis/tcp_connect.hpp",
            "redis/unix_connect.hpp",
            "redis/command.hpp",

            // redis/detail
            "redis/detail/config.hpp"

        ]
    }

    DeepSourceGroup {
        files: [

            // redis
            "tcp_connect.cpp",
            "unix_connect.cpp",
            "command.cpp"

        ]
    }

}
