include(${PROJECT_SOURCE_DIR}/cmake/config/ClangTidy.cmake)

find_package(ClangTidy)

function(add_clang_tidy_target targets excludes)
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

    if (DEFINED CLANG_TIDY_CONFIG_FILE)
        set (CLANG_TIDY_CONFIG_FILE --config-file=${CLANG_TIDY_CONFIG_FILE})
    endif()
    
    add_custom_target(clang-tidy
        COMMENT "Running clang-tidy on files"
        COMMAND ${CLANG_TIDY_BIN} ${CLANG_TIDY_CONFIG_FILE}
        --extra-arg=-I --extra-arg=${CMAKE_FIND_ROOT_PATH}../include
        --extra-arg=-I --extra-arg=${CMAKE_FIND_ROOT_PATH}../include-fixed
        --extra-arg=-I --extra-arg=${CMAKE_FIND_ROOT_PATH}../arm-none-eabi/include
        -p compile_commands.json ${AllSrcs}
    )
endfunction()