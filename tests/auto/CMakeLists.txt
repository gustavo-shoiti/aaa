if(TARGET deep::archive)
    add_subdirectory("archive")
endif()

add_subdirectory("core")
add_subdirectory("cryptography")
add_subdirectory("cryptography-xml")
add_subdirectory("json")
add_subdirectory("xml")
