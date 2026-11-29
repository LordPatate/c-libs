#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

struct message_queue;

void mq_init(struct message_queue *mq);  /* Initialize a message queue. */
int mq_is_open(struct message_queue *mq);  /* Verify if messages can be exchanged. */
void mq_close(struct message_queue *mq);  /* Close the message queue, signaling to the other end that it can be destroyed. */
void mq_destroy(struct message_queue *mq);  /* Release all resources associated to the queue. The queue should have been emptied first. */

#include "message_queue_internal.h"  /* Implementation details. */

#endif /* !MESSAGE_QUEUE_H */
