# Find clang-format
find_program(CLANG_FORMAT_EXE NAMES clang-format)

if(CLANG_FORMAT_EXE)
    message(STATUS "clang-format found: ${CLANG_FORMAT_EXE}")
    
    # Collect all source files
    file(GLOB_RECURSE ALL_SOURCE_FILES
        ${PROJECT_SOURCE_DIR}/src/*.cpp
        ${PROJECT_SOURCE_DIR}/src/*.hpp
        ${PROJECT_SOURCE_DIR}/src/*.h
        ${PROJECT_SOURCE_DIR}/src/*.ipp
        ${PROJECT_SOURCE_DIR}/main/*.cpp
        ${PROJECT_SOURCE_DIR}/main/*.hpp
        ${PROJECT_SOURCE_DIR}/regression/*.cpp
        ${PROJECT_SOURCE_DIR}/regression/*.hpp
        ${PROJECT_SOURCE_DIR}/benchmark/*.cpp
        ${PROJECT_SOURCE_DIR}/benchmark/*.hpp
    )
    
    # Create format target
    add_custom_target(
        format
        COMMAND ${CLANG_FORMAT_EXE} -i -style=file ${ALL_SOURCE_FILES}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Running clang-format on all source files"
        VERBATIM
    )
    
    # Create format-check target (doesn't modify files, just checks)
    add_custom_target(
        format-check
        COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror -style=file ${ALL_SOURCE_FILES}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Checking formatting with clang-format"
        VERBATIM
    )
else()
    message(WARNING "clang-format not found. Format targets will not be available.")
endif()
