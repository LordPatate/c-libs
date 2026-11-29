#ifndef MESSAGE_QUEUE_READER_H
#define MESSAGE_QUEUE_READER_H

#include "message_queue.h"

void *mq_pop(struct message_queue *mq);  /* Dequeue and return the oldest message from the queue. Return NULL if the queue is empty. */

#endif /* !MESSAGE_QUEUE_READER_H */
