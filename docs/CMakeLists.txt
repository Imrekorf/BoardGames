cmake_minimum_required(VERSION 4.0)

doxygen_add_docs(docs
    ${PROJECT_SOURCE_DIR}/src
    COMMENT "Generating documentation"
    CONFIG_FILE ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

add_custom_target(open-docs
    COMMAND ${CMAKE_COMMAND} -E echo "Opening documentation..."
    COMMAND 
        $<$<PLATFORM_ID:Windows>:start>
        $<$<PLATFORM_ID:Darwin>:open>
        $<$<PLATFORM_ID:Linux>:xdg-open>
        "html/index.html"
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/build/docs/
    DEPENDS docs
    COMMENT "Open generated documentation in the default browser"
)