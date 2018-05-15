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
            "redis/detail/config.hpp",

            // redis/result_status_code
            "redis/result_status_code/connect.hpp",
            "redis/result_status_code/reply.hpp"

        ]
    }

    DeepSourceGroup {
        files: [

            // redis
            "tcp_connect.cpp",
            "unix_connect.cpp",
            "command.cpp",

            // redis/result_status_code
            "result_status_code/connect.cpp",
            "result_status_code/reply.cpp"

        ]
    }

}
