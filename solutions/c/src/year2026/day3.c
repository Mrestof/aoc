#include <stdio.h>

#include "myutils.h"

#define MAXLINE 150
#define MAXLINES 150
#define MAXINPUT (MAXLINE*MAXLINES)
char input[MAXINPUT] = {0};
char *lines[MAXLINES];
int nlines = 0;

#define TREE '#'

int find_rects(int tl_row, int tl_col) {
  int cnt = 0;
  int row, col;
  int b_row;
  char cell;
  for (row = tl_row, col = tl_col + 1; (cell = lines[row][col]); col++)
    if (
      cell == TREE &&
      (b_row = row + (col - tl_col)) < nlines &&
      lines[b_row][tl_col] == TREE &&
      lines[b_row][col] == TREE
    )
      cnt++;
  return cnt;
}

int part1() {
  int cnt = 0;
  int row, col;
  char cell;
  for (row = 0; row < nlines; row++)
    // XXX might be better to calculate iterations beforehand
    for (col = 0; (cell = lines[row][col]); col++)
      if (cell == TREE)
        cnt += find_rects(row, col);
  return cnt;
}

int find_rects_rot(int r1, int c1) {
  int cnt = 0;
  int r2, c2, r3, c3, r4, c4;
  char cell;
  for (r2 = r1; r2 < nlines; r2++)
    for (c2 = c1 + 1; (cell = lines[r2][c2]); c2++) {
      if (cell != TREE)
        continue;
      c3 = c1 - (r2 - r1);
      r4 = r2 + (c2 - c1);
      if (c3 < 0 || r4 >= nlines)
        continue;
      r3 = r1 + (c2 - c1);
      c4 = c2 - (r2 - r1);
      if (
        lines[r3][c3] == TREE &&
        lines[r4][c4] == TREE
      )
        cnt++;
    }
  return cnt;
}

int part2() {
  int cnt = 0;
  int row, col;
  char cell;
  for (row = 0; row < nlines; row++)
    for (col = 0; (cell = lines[row][col]); col++)
      if (cell == TREE)
        cnt += find_rects_rot(row, col);
  return cnt;
}

int main() {
  nlines = readall(input, lines, MAXINPUT, MAXLINE);
  printf("part1: %d\n", part1());
  printf("part2: %d\n", part2());
  return 0;
}
