#include "queens.h"

int is_safe(int board[N][N], int row, int col) {

  for (int i = 0; i < row; i++) {
    if (board[i][col] == 1)
      return 0;
  }

  for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
    if (board[i][j] == 1)
      return 0;
  }

  for (int i = row - 1, j = col + 1; i >= 0 && j < N; i--, j++) {
    if (board[i][j] == 1)
      return 0;
  }

  return 1;
}

int solve(int board[N][N], int row, solution_cb on_solution) {
  if (row == N)
    return on_solution(board);

  for (int col = 0; col < N; col++) {
    if (is_safe(board, row, col)) {
      board[row][col] = 1;
      if (solve(board, row + 1, on_solution))
        return 1;
      board[row][col] = 0;
    }
  }
  return 0;
}
