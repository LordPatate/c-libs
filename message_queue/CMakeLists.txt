cmake_minimum_required(VERSION 3.23)

project(MessageQueueProject LANGUAGES C)
add_compile_options(
    -Wall -Wextra
)
# add_compile_options(
#     -g -O0
# )

add_library(MessageQueue)
target_sources(MessageQueue
PRIVATE
    message_queue.c
    message_queue_internal.h
PUBLIC
    FILE_SET HEADERS
    FILES
        message_queue.h
        message_queue_writer.h
        message_queue_reader.h
)
target_link_libraries(MessageQueue
PUBLIC
    pthread
)

add_executable(TestMessageQueue)
target_sources(TestMessageQueue
PRIVATE
    test_mq.c
)
target_link_libraries(TestMessageQueue
PUBLIC
    MessageQueue
)
