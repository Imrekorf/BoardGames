cmake_minimum_required(VERSION 4.0)

# Project configuration
project(BoardGames
    DESCRIPTION "Collection of classic board games"
    VERSION 1.0.0
    LANGUAGES C CXX ASM)

include(ProcessorCount)
include(FetchContent)
include(cmake/config/ProjectOptions.cmake)

set(ENABLE_DOCS ON CACHE BOOL "Enable documentation generation with Doxygen")

# Only do these if this is the main project, and not if it is included through add_subdirectory
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    # Let's nicely support folders in IDEs
    set_property(GLOBAL PROPERTY USE_FOLDERS ON)

    set(CMAKE_EXPORT_COMPILE_COMMANDS 	TRUE 	CACHE INTERNAL "")
    # Testing only available if this is the main app
    # Note this needs to be done in the main CMakeLists
    # since it calls enable_testing, which must be in the
    # main CMakeLists.
    if (TARGET_GROUP STREQUAL test)
        message(STATUS "Enabling testing")
        set_property(GLOBAL PROPERTY CTEST_TARGETS_ADDED 1) # Disable default CTest targets
        FetchContent_Declare(Unity
            GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
            GIT_TAG v2.6.1
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(Unity)
        include(CTest)
    endif()
endif()

# Docs only available if this is the main app
find_package(Doxygen)
if(NOT Doxygen_FOUND AND ENABLE_DOCS)
    FetchContent_Declare(doxygen
        URL https://github.com/doxygen/doxygen/releases/download/Release_1_14_0/doxygen-1.14.0.src.tar.gz
    )
    FetchContent_MakeAvailable(doxygen)
    add_subdirectory(docs)
elseif(DOXYGEN_FOUND AND ENABLE_DOCS)
    message(STATUS "Doxygen found, building docs")
    add_subdirectory(docs)
else()
    message(STATUS "Doxygen not found, not building docs")
endif()

# Configure tooling
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake/modules
                      ${CMAKE_MODULE_PATH})

include(${CMAKE_CURRENT_LIST_DIR}/cmake/scripts/ClangFormat.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/cmake/scripts/ClangTidy.cmake)

set(AllTargets "")

add_subdirectory(lib)
add_subdirectory(src)
add_subdirectory(tests)

# Code format & static analysis
set(CLANG_FORMAT_EXCLUDE_PATTERNS
    "src/version."
)

add_clang_format_target(
    "${AllTargets}"
    "${CLANG_FORMAT_EXCLUDE_PATTERNS}"
)

add_clang_tidy_target(
    "${AllTargets}"
    "${CLANG_FORMAT_EXCLUDE_PATTERNS}"
)
