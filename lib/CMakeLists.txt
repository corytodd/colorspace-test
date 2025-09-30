set(LIB colorspace)

set(SOURCES
    cielab.c
    hsl.c
    oklab.c
    rgb.c
)

add_library(${LIB} ${SOURCES})
add_library(${PROJECT_NAME}::${LIB} ALIAS ${LIB})
target_link_libraries(${LIB} PUBLIC m)
target_include_directories(${LIB} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Run cloc to count lines of code for each source file
find_program(CLOC_EXECUTABLE cloc)
if(CLOC_EXECUTABLE)
    set(CLOC_OUTPUT_FILE "${CMAKE_BINARY_DIR}/cloc_output.txt")
    add_custom_target(count_lines
        COMMAND ${CMAKE_COMMAND} -E echo "Counting lines of code..."
        COMMAND ${CMAKE_COMMAND} -E rm -f ${CLOC_OUTPUT_FILE}
        COMMENT "Counting lines of code in source files"
    )
    add_custom_command(
        TARGET count_lines
        POST_BUILD
        COMMAND ${CLOC_EXECUTABLE} ${SOURCE_FILE} --by-file --report-file=${CLOC_OUTPUT_FILE} *.c
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Counting lines in ${SOURCE_FILE}"
    )
    message(STATUS "Run 'make count_lines' to count lines of code")
else()
    message(STATUS "cloc not found, skipping line count target")
endif()
