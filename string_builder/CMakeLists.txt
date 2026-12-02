cmake_minimum_required(VERSION 3.23)

project(StringBuilderProject LANGUAGES C)

add_library(StringBuilder)
target_sources(StringBuilder
    PRIVATE
        string_builder.c
    PUBLIC
        FILE_SET HEADERS
        FILES
            string_builder.h
            string_builder_internals.h
)
target_compile_options(StringBuilder
PUBLIC
    -Wall
    -Wextra
)
