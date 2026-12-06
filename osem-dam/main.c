#include <stdio.h>
#include <string.h>

#include "queens.h"

enum { MODE_FIRST, MODE_ALL, MODE_COUNT };
static int mode;
static int count = 0;
static int write_error = 0;

static int print_board(int board[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      const char *s = board[i][j] == 1 ? "Q " : (i + j) % 2 == 0 ? "- " : "  ";
      if (printf("%s", s) < 0)
        return 1;
    }
    if (printf("\n") < 0)
      return 1;
  }
  return 0;
}

static int on_solution(int board[N][N]) {
  count++;
  if (mode != MODE_COUNT) {
    if (print_board(board) || printf("\n") < 0)
      write_error = 1;
  }
  return mode == MODE_FIRST || write_error;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Pouzitie: %s --first | --all | --count\n", argv[0]);
    return 1;
  }

  if (strcmp(argv[1], "--first") == 0)
    mode = MODE_FIRST;
  else if (strcmp(argv[1], "--all") == 0)
    mode = MODE_ALL;
  else if (strcmp(argv[1], "--count") == 0)
    mode = MODE_COUNT;
  else {
    fprintf(stderr, "Neznamy prepinac: %s\n", argv[1]);
    return 1;
  }

  int board[N][N] = {0};
  solve(board, 0, on_solution);

  if (mode == MODE_COUNT && printf("%d\n", count) < 0)
    write_error = 1;

  if (fflush(stdout) != 0 || write_error)
    return 1;
  return 0;
}
