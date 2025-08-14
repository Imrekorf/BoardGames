cmake_minimum_required(VERSION 4.0)

if (NOT C_WARNING_FLAGS AND NOT CXX_WARNING_FLAGS)
    message(FATAL_ERROR "C_WARNING_FLAGS and CXX_WARNING_FLAGS must be set in the presets")
endif()

if (NOT CMAKE_BUILD_TYPE)
    message(FATAL_ERROR "CMAKE_BUILD_TYPE must be set in the presets")
endif()

# Create template for project options
add_library(options INTERFACE)
add_library(${PROJECT_NAME}::options ALIAS options)

target_compile_features(options INTERFACE c_std_23 cxx_std_23)

set_target_properties(options PROPERTIES
    CXX_EXTENSIONS OFF
    EXPORT_COMPILE_COMMANDS TRUE
    C_STANDARD_REQUIRED ON
    CXX_STANDARD_REQUIRED ON
)

target_compile_options(options INTERFACE
    ${C_WARNING_FLAGS}
    ${CXX_WARNING_FLAGS}
)


target_compile_definitions(options PUBLIC
    ${DEFINES}
)