#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

struct message_queue;

int mq_init(struct message_queue *mq);  /* Initialize a message queue. Return 0 on success. */
int mq_is_open(struct message_queue *mq);  /* Verify if messages can be exchanged. */
int mq_close(struct message_queue *mq);  /* Close the message queue, signaling to the other end that it can be destroyed. Return 0 on success. */
int mq_destroy(struct message_queue *mq);  /* Release all resources associated to the queue. The queue should have been emptied first. Return 0 on success. */

#include "message_queue_internal.h"  /* Implementation details. */

#endif /* !MESSAGE_QUEUE_H */
