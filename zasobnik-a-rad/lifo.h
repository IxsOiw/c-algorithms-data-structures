#ifndef LIFO_H
#define LIFO_H

typedef struct {
  int *data;
  int capacity;
  int length;
} lifo;

void lifo_init(lifo *stack, int size);
int lifo_push(lifo *stack, int num);
int lifo_pop(lifo *stack, int *out_value);
int lifo_count(const lifo *stack);
void lifo_print(const lifo *stack);
void lifo_destroy(lifo *stack);

#endif
