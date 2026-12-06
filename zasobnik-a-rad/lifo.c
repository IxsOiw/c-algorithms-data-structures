#include <stdio.h>
#include <stdlib.h>

#include "lifo.h"

void lifo_init(lifo *stack, int size) {
  if (stack == NULL)
    return;

  if (stack->data != NULL) {
    if (stack->capacity != size) {
      free(stack->data);
      stack->data = (size > 0) ? malloc(size * sizeof(int)) : NULL;
      stack->capacity = (stack->data != NULL) ? size : 0;
    }
  } else {
    stack->data = (size > 0) ? malloc(size * sizeof(int)) : NULL;
    stack->capacity = (stack->data != NULL) ? size : 0;
  }

  stack->length = 0;
}

int lifo_push(lifo *stack, int num) {
  if (stack == NULL || stack->data == NULL ||
      stack->length >= stack->capacity) {
    return 0;
  }

  stack->data[stack->length] = num;
  stack->length++;

  return 1;
}

int lifo_pop(lifo *stack, int *out_value) {
  if (stack == NULL || stack->length == 0) {
    return 0;
  }

  stack->length--;
  if (out_value != NULL) {
    *out_value = stack->data[stack->length];
  }

  return 1;
}

int lifo_count(const lifo *stack) {
  return (stack != NULL) ? stack->length : 0;
}

void lifo_print(const lifo *stack) {
  if (stack == NULL || stack->length == 0) {
    printf("Stack is empty!\n");
    return;
  }

  printf("Stack: ");
  for (int i = 0; i < stack->length; i++) {
    printf("%d ", stack->data[i]);
  }
  printf("\n");
}

void lifo_destroy(lifo *stack) {
  if (stack == NULL)
    return;
  free(stack->data);
  stack->data = NULL;
  stack->capacity = 0;
  stack->length = 0;
}
