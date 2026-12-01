
#include <poll.h>
#include <pthread.h>
#include <unistd.h>
#include "message_queue_writer.h"
#include "message_queue_reader.h"

struct printer_args {
    struct message_queue mq;
    int output_fd;
};

struct char_array {
    char *data;
    size_t size;
};

void *printer(void *arg) {
    struct printer_args *args = arg;
    struct message_queue *mq = &args->mq;
    int fd = args->output_fd;
    struct char_array *msg;
    while (mq_is_open(mq)) {
        while ((msg = mq_pop(mq))) {
            write(fd, msg->data, msg->size);
            free(msg->data);
            free(msg);
        }
        sleep(1);
    }
    while ((msg = mq_pop(mq))) {
        write(fd, msg->data, msg->size);
        free(msg->data);
        free(msg);
    }
    mq_destroy(mq);
    pthread_exit(0);
}

void broadcast(int input_fd, int *output_fds, nfds_t nb_outputs) {
    struct printer_args *args = malloc(sizeof (struct printer_args) * nb_outputs);
    pthread_t *threads = malloc(sizeof (pthread_t) * nb_outputs);
    for (nfds_t thread_i = 0; thread_i < nb_outputs; ++thread_i) {
        args[thread_i].output_fd = output_fds[thread_i];
        mq_init(&args[thread_i].mq);
        pthread_create(&threads[thread_i], NULL, printer, &args[thread_i].mq);
    }
    struct pollfd pollfd = {
        .fd = input_fd,
        .events = POLLIN | POLLHUP,
    };
    static const unsigned bufsize = 256;
    char buf[bufsize];
    ssize_t bytes_read = 1;
    while (bytes_read > 0) {
        poll(&pollfd, 1, -1);
        bytes_read = read(input_fd, buf, bufsize);
        if (bytes_read > 0) {
            for (nfds_t thread_i = 0; thread_i < nb_outputs; ++thread_i) {
                struct char_array *msg = malloc(sizeof (struct char_array));
                msg->data = malloc(bytes_read);
                for (ssize_t i = 0; i < bytes_read; ++i) {
                    msg->data[i] = buf[i];
                }
                msg->size = bytes_read;
                mq_push(&args[thread_i].mq, msg);
            }
        }
    }
    for (nfds_t thread_i = 0; thread_i < nb_outputs; ++thread_i) {
        mq_close(&args[thread_i].mq);
    }
    for (nfds_t thread_i = 0; thread_i < nb_outputs; ++thread_i) {
        void *ret_val;
        pthread_join(threads[thread_i], &ret_val);
    }
    free(threads);
    free(args);
}

#include <stdio.h>
#include <fcntl.h>

int main(int argc, char **argv) {
    static const int max_args = 16;
    if (argc - 1 < 1 || max_args < argc - 1) {
        printf("Usage: %s files... (up to %d)\n", argv[0], max_args);
        return 1;
    }
    int fds[max_args];
    for (int file_i = 0; file_i < argc - 1; ++file_i) {
        fds[file_i] = open(argv[file_i + 1], O_CREAT | O_WRONLY);
    }
    broadcast(fileno(stdin), fds, argc - 1);
    for (int file_i = 0; file_i < argc - 1; ++file_i) {
        close(fds[file_i]);
    }
}
