include(${PROJECT_SOURCE_DIR}/cmake/config/ClangFormat.cmake)

find_package(ClangFormat)

function(add_clang_format_target targets excludes)
    set(AllSrcs "")
    foreach (target ${targets})
        get_target_property(SRCs ${target} SOURCES)
        list(APPEND AllSrcs ${SRCs})
    endforeach()

    if (DEFINED excludes AND NOT excludes STREQUAL "")
        foreach (SOURCE_FILE ${AllSrcs})
            foreach (EXCLUDE_PATTERN ${excludes})
                string(FIND ${SOURCE_FILE} ${EXCLUDE_PATTERN} EXCLUDE_FOUND) 
                if (NOT ${EXCLUDE_FOUND} EQUAL -1) 
                    list(REMOVE_ITEM AllSrcs ${SOURCE_FILE})
                endif()
            endforeach()
        endforeach()
    endif()

    add_custom_target(clang-format
        COMMENT "Running clang-format to change files"
        COMMAND ${CLANG_FORMAT_BIN}
        -style=file
        -i
        ${AllSrcs}
    )

    add_custom_target(clang-format-check
        COMMENT "Checking clang-format changes"
        COMMAND bash ${PROJECT_SOURCE_DIR}/cmake/scripts/ClangFormatCheck.sh ${AllSrcs}
    )
endfunction()