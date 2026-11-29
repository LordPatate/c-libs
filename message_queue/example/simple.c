#include <stdio.h>
#include <string.h>
#include <unistd.h>

struct char_array {
    char *data;
    size_t size;
};

#include "message_queue_reader.h"

void *printer(void *arg) {
    struct message_queue *mq = arg;
    struct char_array *msg;
    while (mq_is_open(mq)) {
        while ((msg = mq_pop(mq))) {
            fwrite(msg->data, 1, msg->size, stdout);
            putc('\n', stdout);
        }
        sleep(1);
    }
    while ((msg = mq_pop(mq))) {
        fwrite(msg->data, 1, msg->size, stdout);
        putc('\n', stdout);
    }
    mq_destroy(mq);
    pthread_exit(0);
}

#include "message_queue_writer.h"

int main(int argc, char **argv) {
    static const int max_argc = 16;
    if (argc - 1 < 1 || max_argc < argc - 1) {
        printf("Usage: %s ARGS... (up to %d)\n", argv[0], max_argc);
        return 1;
    }
    struct message_queue mq;
    pthread_t printer_thread;
    struct char_array messages[max_argc];
    int err;
    #define CHECKERR(func) if (err) { perror(#func); return err; }

    err = mq_init(&mq); CHECKERR(mq_init);
    err = pthread_create(&printer_thread, NULL, printer, &mq); CHECKERR(pthread_create);
    err = pthread_detach(printer_thread); CHECKERR(pthread_detach);
    for (int i = 1; i < argc; ++i) {
        messages[i - 1] = (struct char_array) {
            .data = argv[i],
            .size = strlen(argv[i]),
        };
        err = mq_push(&mq, &messages[i - 1]); CHECKERR(mq_push);
    }
    mq_close(&mq);
    pthread_exit(0);

    #undef CHECKERR
}
