cmake_minimum_required(VERSION 3.27..4.0)

add_subdirectory(core)

# define the compile target
add_executable(${PROJECT_NAME})
set(AllTargets ${AllTargets} ${PROJECT_NAME} PARENT_SCOPE)

target_sources(${PROJECT_NAME} PRIVATE
    main.cpp
    PRIVATE FILE_SET HEADERS
    BASE_DIRS ${PROJECT_CURRENT_SOURCE_DIR}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PUBLIC
    ${PROJECT_NAME}::options
    ${PROJECT_NAME}::lCore
)

target_link_options(
    ${PROJECT_NAME} PUBLIC
)

target_link_directories(${PROJECT_NAME} PUBLIC
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/lib/
)