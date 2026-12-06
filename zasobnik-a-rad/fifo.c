#include <stdio.h>
#include <stdlib.h>

#include "fifo.h"

void fifo_init(fifo *queue, int size) {
  if (queue == NULL)
    return;

  if (queue->data != NULL) {
    if (queue->capacity != size) {
      free(queue->data);
      queue->data = (size > 0) ? malloc(size * sizeof(int)) : NULL;
      queue->capacity = (queue->data != NULL) ? size : 0;
    }
  } else {
    queue->data = (size > 0) ? malloc(size * sizeof(int)) : NULL;
    queue->capacity = (queue->data != NULL) ? size : 0;
  }

  queue->length = 0;
  queue->front = 0;
  queue->back = 0;
}

int fifo_enqueue(fifo *queue, int num) {
  if (queue == NULL || queue->data == NULL ||
      queue->length >= queue->capacity) {
    return 0;
  }

  queue->data[queue->back] = num;
  queue->back = (queue->back + 1) % queue->capacity;
  queue->length++;

  return 1;
}

int fifo_dequeue(fifo *queue, int *out_value) {
  if (queue == NULL || queue->length == 0) {
    return 0;
  }

  if (out_value != NULL) {
    *out_value = queue->data[queue->front];
  }

  queue->front = (queue->front + 1) % queue->capacity;
  queue->length--;

  return 1;
}

int fifo_count(const fifo *queue) {
  return (queue != NULL) ? queue->length : 0;
}

void fifo_print(const fifo *queue) {
  if (queue == NULL || queue->length == 0) {
    printf("Queue is empty!\n");
    return;
  }

  printf("Queue: ");
  for (int i = 0; i < queue->length; i++) {
    int index = (queue->front + i) % queue->capacity;
    printf("%d ", queue->data[index]);
  }
  printf("\n");
}

void fifo_destroy(fifo *queue) {
  if (queue == NULL)
    return;
  free(queue->data);
  queue->data = NULL;
  queue->capacity = 0;
  queue->length = 0;
  queue->front = 0;
  queue->back = 0;
}
