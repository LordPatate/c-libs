cmake_minimum_required(VERSION 3.23)

project(LinkedListsProject LANGUAGES C)

add_library(LinkedLists)
target_sources(LinkedLists
    PRIVATE
        linked_lists.c
    PUBLIC
        FILE_SET HEADERS
        FILES
            linked_lists.h
)
target_compile_options(LinkedLists
PUBLIC
    -Wall
    -Wextra
)
target_link_libraries(LinkedLists
PUBLIC
    ResOrErr
)

add_subdirectory(res_or_err)
