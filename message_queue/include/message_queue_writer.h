#ifndef MESSAGE_QUEUE_WRITER_H
#define MESSAGE_QUEUE_WRITER_H

#include "message_queue.h"

int mq_push(struct message_queue *mq, void *message);  /* Enqueue the message. */

#endif /* !MESSAGE_QUEUE_WRITER_H */
