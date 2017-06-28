include(deep_library)

project(core)

set(DEEP_COREPROJECT_HEADERS "include/deepfw/core.hpp"
                             "include/deepfw/core/type_traits.hpp"
                             "include/deepfw/core/aligned_storage.hpp"
                             "include/deepfw/core/optional.hpp"
                             "include/deepfw/core/enum.hpp"
                             "include/deepfw/core/static_assert.hpp"
                             "include/deepfw/core/reference_wrapper.hpp"
                             "include/deepfw/core/date.hpp"
                             "include/deepfw/core/time.hpp"
                             "include/deepfw/core/datetime.hpp"
                             "include/deepfw/core/minmax.hpp"
                             "include/deepfw/core/variant.hpp"
                             "include/deepfw/core/cxx_compatibility.hpp"
                             "include/deepfw/core/decimal.hpp"
                             "include/deepfw/core/byte_array.hpp"
                             "include/deepfw/core/utility.hpp"
                             "include/deepfw/core/adjust_integral.hpp"

                             #detail
                             "include/deepfw/core/detail/config.hpp"
                             "include/deepfw/core/detail/compilerdetection.hpp")

set(DEEP_COREPROJECT_SOURCES "src/optional.cpp"
                             "src/date.cpp"
                             "src/time.cpp"
                             "src/datetime.cpp"
                             "src/decimal.cpp"
                             "src/byte_array.cpp")

deep_library_add("core" SOURCES ${DEEP_COREPROJECT_SOURCES} HEADERS ${DEEP_COREPROJECT_HEADERS})

deep_library_add_include_dir("core" "${PROJECT_SOURCE_DIR}/include" PUBLIC)
