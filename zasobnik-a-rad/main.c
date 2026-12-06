#include <stdio.h>
#include <stdlib.h>

#include "fifo.h"
#include "lifo.h"

#define MAX_SIZE 16

int main(void) {
  fifo queue = {0};
  lifo stack = {0};
  int val = -999;

  fifo_init(&queue, MAX_SIZE);
  lifo_init(&stack, MAX_SIZE);

  for (int i = -5; i < 11; i++) // 16 prvkov (-5 až 10)
  {
    lifo_push(&stack, i);
  }

  // 0
  if (!lifo_push(&stack, 100)) {
    printf("LIFO plne (OK)\n");
  }

  if (lifo_pop(&stack, &val)) {
    printf("LIFO pop: %d (ocakavane 10)\n", val);
  }

  for (int i = 0; i < MAX_SIZE; i++) {
    fifo_enqueue(&queue, i * -1); // 0, -1, -2 ... -15
  }

  for (int i = 0; i < 5; i++) {
    fifo_dequeue(&queue, &val);
  }
  for (int i = 100; i < 105; i++) {
    fifo_enqueue(&queue, i);
  }
  printf("FIFO pocet prvkov: %d (ocakavane 16)\n", fifo_count(&queue));

  fifo_init(&queue, MAX_SIZE);
  val = 42;
  if (!fifo_dequeue(&queue, &val) && val == 42) {
    printf("FIFO prazdne po re-inite, val nezmenene: %d (OK)\n", val);
  }

  fifo_destroy(&queue);
  lifo_destroy(&stack);

  return 0;
}
