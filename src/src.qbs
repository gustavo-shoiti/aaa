import qbs

Project {
    references: [
        "core/core.qbs",
        "xml/xml.qbs",
        "cryptography/cryptography.qbs",
        "redis/redis.qbs"
    ]
}
