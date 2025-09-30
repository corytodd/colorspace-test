set(APP demo)

set(SOURCES main.c)

add_executable(${APP} ${SOURCES})
target_link_libraries(${APP} PRIVATE
    colorspace
)

add_executable(bench bench.cpp)
target_link_libraries(bench PRIVATE
    benchmark::benchmark
    colorspace
)
