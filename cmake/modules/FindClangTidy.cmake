# Find Clang Tidy
#
if(NOT CLANG_TIDY_BIN_NAME)
    set(CLANG_TIDY_BIN_NAME clang-tidy)
endif()

# if custom path check there first
if(CLANG_TIDY_ROOT_DIR)
    find_program(CLANG_TIDY_BIN 
        NAMES ${CLANG_TIDY_BIN_NAME}
        PATHS "${CLANG_TIDY_ROOT_DIR}"
        NO_DEFAULT_PATH)
else()
    find_program(CLANG_TIDY_BIN 
        NAMES ${CLANG_TIDY_BIN_NAME}
    )
endif()


include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(
    ClangTidy
    DEFAULT_MSG 
    CLANG_TIDY_BIN)

if(NOT ClangTidy_FOUND)
    message(WARNING "clang-tidy not found.")
endif()
