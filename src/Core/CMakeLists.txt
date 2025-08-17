cmake_minimum_required(VERSION 4.0)

add_library(lCore)
add_library(${PROJECT_NAME}::lCore ALIAS lCore)
set(AllTargets ${AllTargets} ${PROJECT_NAME}::lCore PARENT_SCOPE)

target_sources(lCore PRIVATE
    PUBLIC FILE_SET HEADERS
    BASE_DIRS ${PROJECT_CURRENT_SOURCE_DIR}
)
add_subdirectory(Model)
add_subdirectory(Controller)

# Link libraries
target_link_libraries(lCore PUBLIC
    ${PROJECT_NAME}::options
)

target_link_options(
    lCore PUBLIC
)

target_link_directories(lCore PUBLIC
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/lib/
)