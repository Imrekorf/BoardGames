# Find Clang format
# 
# 
if(NOT CLANG_FORMAT_BIN_NAME)
	set(CLANG_FORMAT_BIN_NAME clang-format)
endif()

# if custom path check there first
if(CLANG_FORMAT_ROOT_DIR)
    find_program(CLANG_FORMAT_BIN 
        NAMES ${CLANG_FORMAT_BIN_NAME}
        PATHS "${CLANG_FORMAT_ROOT_DIR}"
        NO_DEFAULT_PATH)
else()
    find_program(CLANG_FORMAT_BIN 
        NAMES ${CLANG_FORMAT_BIN_NAME}
    )
endif()



include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(
    ClangFormat
    DEFAULT_MSG 
    CLANG_FORMAT_BIN)

if(NOT ClangFormat_FOUND)
    message(WARNING "clang-format not found.")
endif()