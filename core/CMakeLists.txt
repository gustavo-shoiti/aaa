include(deepfw_library)

project(core)

set(DEEP_COREPROJECT_HEADERS "include/deepframework/core.hpp"
                             "include/deepframework/core/config.hpp"
                             "include/deepframework/core/compilerdetection.hpp")

set(DEEP_COREPROJECT_SOURCES "src/dummy.cpp")

#foreach(_cxxfeature ${DEEPFW_CXX_SUPPORTED_FEATURES})
#    if(_cxxfeature STREQUAL "rvalue_reference")
#        set(DEEPFW_CXXFEATURE_RVALUEREF TRUE)
#    elseif(_cxxfeature STREQUAL "reference_qualifiers")
#        set(DEEPFW_CXXFEATURE_REFQUALIFIERS TRUE)
#    elseif(_cxxfeature STREQUAL "defaulted_deleted_functions")
#        set(DEEPFW_CXXFEATURE_DEFAULTEDDELETEDFUNCTIONS TRUE)
#    elseif(_cxxfeature STREQUAL "nullptr")
#        set(DEEPFW_CXXFEATURE_NULLPTR TRUE)
#    elseif(_cxxfeature STREQUAL "noexcept")
#        set(DEEPFW_CXXFEATURE_NOEXCEPT TRUE)
#    elseif(_cxxfeature STREQUAL "constexpr")
#        set(DEEPFW_CXXFEATURE_CONSTEXPR TRUE)
#    elseif(_cxxfeature STREQUAL "relaxed_constexpr")
#        set(DEEPFW_CXXFEATURE_RELAXEDCONSTEXPR TRUE)
#    elseif(_cxxfeature STREQUAL "lambda_constexpr")
#        set(DEEPFW_CXXFEATURE_LAMBDACONSTEXPR TRUE)
#    else()
#        message(FATAL_ERROR "C++ feature not recognized: ${_cxxfeature}")
#    endif()
#endforeach()

#set(DEEPFW_COREMODULE_INPUTCONFIG "${PROJECT_SOURCE_DIR}/include/deepframework/core/config.hpp.in")
#set(DEEPFW_COREMODULE_OUTPUTCONFIG "${PROJECT_BINARY_DIR}/include/deepframework/core/config.hpp")

#configure_file(${DEEPFW_COREMODULE_INPUTCONFIG} ${DEEPFW_COREMODULE_OUTPUTCONFIG})

deepfw_library_add("core" SOURCES ${DEEP_COREPROJECT_SOURCES} HEADERS ${DEEP_COREPROJECT_HEADERS})

deepfw_library_add_include_dir("core" "${PROJECT_SOURCE_DIR}/include")
#deepfw_library_add_include_dir("core" "${PROJECT_BINARY_DIR}/include")
