#ifndef FIFO_H
#define FIFO_H

typedef struct {
  int *data;
  int capacity;
  int length;
  int front;
  int back;
} fifo;

void fifo_init(fifo *queue, int size);
int fifo_enqueue(fifo *queue, int num);
int fifo_dequeue(fifo *queue, int *out_value);
int fifo_count(const fifo *queue);
void fifo_print(const fifo *queue);
void fifo_destroy(fifo *queue);

#endif
