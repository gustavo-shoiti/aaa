import qbs

DeepLibrary {
    condition: !qbs.targetOS.contains("windows")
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

            "redis.hpp",

            // redis
            "redis/tcp_connect.hpp",
            "redis/unix_connect.hpp",
            "redis/command.hpp",
            "redis/reply.hpp",
            "redis/context.hpp",

            // redis/detail
            "redis/detail/config.hpp",
            "redis/detail/key_data.hpp",
            "redis/detail/reply_data.hpp",

            // redis/result_status_code
            "redis/result_status_code/connect.hpp",
            "redis/result_status_code/reply.hpp",

            // redis/key
            "redis/key/bytes.hpp",
            "redis/key/integer.hpp",
            "redis/key/string.hpp",
            "redis/key/list.hpp"
        ]
    }

    DeepSourceGroup {
        files: [

            // redis
            "tcp_connect.cpp",
            "unix_connect.cpp",
            "command.cpp",
            "reply.cpp",
            "context.cpp",

            // redis/detail
            "detail/reply_data.cpp",

            // redis/result_status_code
            "result_status_code/connect.cpp",
            "result_status_code/reply.cpp",

            // redis/key
            "key/bytes.cpp",
            "key/integer.cpp",
            "key/string.cpp"

        ]
    }

}
