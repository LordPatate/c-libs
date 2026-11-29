cmake_minimum_required(VERSION 3.23)

project(MessageQueueProject LANGUAGES C)
add_compile_options(
    -Wall -Wextra
)
# add_compile_options(
#     -g -O0
# )

include_directories(include source)

add_library(MessageQueue)
target_sources(MessageQueue
PRIVATE
    source/message_queue.c
    source/message_queue_internal.h
PUBLIC
    FILE_SET HEADERS
    FILES
        include/message_queue.h
        include/message_queue_writer.h
        include/message_queue_reader.h
)
target_link_libraries(MessageQueue
PUBLIC
    pthread
)

add_executable(SimpleExample)
target_sources(SimpleExample
PRIVATE
    example/simple.c
)
target_link_libraries(SimpleExample
PUBLIC
    MessageQueue
)

add_executable(BroadcastExample)
target_sources(BroadcastExample
PRIVATE
    example/broadcast.c
)
target_link_libraries(BroadcastExample
PUBLIC
    MessageQueue
)
