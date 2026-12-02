cmake_minimum_required(VERSION 3.23)

project(PrefixTreesProject LANGUAGES C)

include_directories(linked_lists)

add_library(PrefixTrees)
target_sources(PrefixTrees
    PRIVATE
        prefix_trees.c
        linked_lists/linked_lists.c
    PUBLIC
        FILE_SET HEADERS
        FILES
            prefix_trees.h
            prefix_trees_internals.h
            linked_lists/linked_lists.h
)
target_link_libraries(PrefixTrees
PUBLIC
    ResOrErr
    LinkedLists
    StringBuilder
)
target_compile_options(PrefixTrees
PUBLIC
    -Wall
    -Wextra
)

add_subdirectory(res_or_err)
add_subdirectory(string_builder)
