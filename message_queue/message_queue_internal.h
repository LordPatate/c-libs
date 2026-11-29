#ifndef MESSAGE_QUEUE_INTERNAL_H
#define MESSAGE_QUEUE_INTERNAL_H

#include "message_queue.h"

enum queue_state {
    MQ_CLOSED,
    MQ_OPEN,
};

struct message_box {
    struct message_box *next;
    void *message;
};

struct message_queue {
    enum queue_state state;
    pthread_mutex_t lock;
    struct message_box *top;
};

#endif /* !MESSAGE_QUEUE_INTERNAL_H */
