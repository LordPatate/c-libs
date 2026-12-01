cmake_minimum_required(VERSION 3.23)

project(TravelingSalesmanProject LANGUAGES C)
add_compile_options(
    -Wall -Wextra
)
add_compile_options(
    -g -O0
)

add_subdirectory(tiny_set)

include_directories(include sources tiny_set/include)

add_library(TravelingSalesman)
target_sources(TravelingSalesman
PRIVATE
    sources/tsp.c
PUBLIC
    FILE_SET HEADERS
    FILES
        include/tsp.h
)
target_link_libraries(TravelingSalesman
PUBLIC
    TinySet
)

add_executable(SimpleTSPExample)
target_sources(SimpleTSPExample
PRIVATE
    examples/simple.c
)
target_link_libraries(SimpleTSPExample
PUBLIC
    TravelingSalesman
)
