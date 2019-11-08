set(gtest_force_shared_crt ON CACHE BOOL "Always use msvcrt.dll")
set(INSTALL_GTEST OFF CACHE BOOL "Never install the googletest library")

add_subdirectory("googletest")
