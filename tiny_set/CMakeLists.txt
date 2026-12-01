cmake_minimum_required(VERSION 3.23)

project(TinySetProject LANGUAGES C)

add_compile_options(
    -Wall -Wextra
)
# add_compile_options(
#     -g -O0
# )

include_directories(include sources)

add_library(TinySet)
target_sources(TinySet
PRIVATE
    sources/tiny_set.c
PUBLIC
    FILE_SET HEADERS
    FILES
        include/tiny_set.h
        include/tiny_set_macro_definitions.h
)

add_executable(SimpleExample)
target_sources(SimpleExample
PRIVATE
    examples/test.c
)
target_link_libraries(SimpleExample
PUBLIC
    TinySet
)
