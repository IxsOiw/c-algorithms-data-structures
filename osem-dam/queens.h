#ifndef QUEENS_H
#define QUEENS_H

#define N 8

typedef int (*solution_cb)(int board[N][N]);

int is_safe(int board[N][N], int row, int col);
int solve(int board[N][N], int row, solution_cb on_solution);

#endif
