cmake_minimum_required(VERSION 3.23)

project(MessageQueue LANGUAGES C)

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
target_compile_options(MessageQueue
PUBLIC
    -Wall -Wextra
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
target_compile_options(TestMessageQueue
PUBLIC
    -Wall -Wextra
    -g
)
target_link_options(TestMessageQueue
PUBLIC
    -fsanitize=address
)
