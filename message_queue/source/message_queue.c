#include "message_queue_internal.h"
#include "message_queue_reader.h"
#include "message_queue_writer.h"


int mq_init(struct message_queue *mq) {
    int err;
    mq->state = MQ_OPEN;
    err = pthread_mutex_init(&mq->lock, NULL);
    mq->last_pushed = NULL;
    return err;
}

int mq_is_open(struct message_queue *mq) {
    enum queue_state state;
    pthread_mutex_lock(&mq->lock);
    state = mq->state;
    pthread_mutex_unlock(&mq->lock);
    return state == MQ_OPEN;
}

void mq_close(struct message_queue *mq) {
    pthread_mutex_lock(&mq->lock);
    mq->state = MQ_CLOSED;
    pthread_mutex_unlock(&mq->lock);
}

void mq_destroy(struct message_queue *mq) {
    pthread_mutex_destroy(&mq->lock);
}

int mq_push(struct message_queue *mq, void *message) {
    int err = 0;
    pthread_mutex_lock(&mq->lock);
    struct message_box *box = malloc(sizeof (struct message_box));
    if (!box) { err = ENOMEM; }
    else {
        box->message = message;
        if (mq->last_pushed) {
            box->next = mq->last_pushed->next;
            mq->last_pushed->next = box;
        } else {
            box->next = box;
        }
        mq->last_pushed = box;
    }
    pthread_mutex_unlock(&mq->lock);
    return err;
}

void *mq_pop(struct message_queue *mq) {
    void *message = 0;
    pthread_mutex_lock(&mq->lock);
    if (mq->last_pushed) {
        struct message_box *box = mq->last_pushed->next;
        message = box->message;
        if (box == mq->last_pushed) {
            mq->last_pushed = 0;
        } else {
            mq->last_pushed->next = box->next;
        }
        free(box);
    }
    pthread_mutex_unlock(&mq->lock);
    return message;
}
