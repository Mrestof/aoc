#include <stdio.h>
#include <stdlib.h>

#include "myutils.h"

#define MAXLINE 100
#define MAXLINES 1
#define MAXINPUT (MAXLINE*MAXLINES)
char input[MAXINPUT] = {0};
char *lines[MAXLINES];
int nlines = 0;

#define MAX_OPS 20
#define MAX_NUMS 100

typedef enum {
  APP,
  MUL,
  DIV,
  REP,
  OCT,
  DEL,
} OpType;
typedef struct {
  OpType type;
  int n1;
  int n2;
} Op;

int parse_ops(Op ops[MAX_OPS], char *line) {
  return 0;
}

int apply_op(int x, Op op) {
  char sx[10];
  switch (op.type) {
    case APP:
      return x * 10 + op.n1;
    case MUL:
      return x * op.n1;
    case DIV:
      return x / op.n1;
    case DEL:
      return x / 10;
    case OCT:
      sprintf(sx, "%o", x);
      return atoi(sx);
    case REP:
      char from, to;
      from = '0' + op.n1;
      to = '0' + op.n2;
      sprintf(sx, "%d", x);
      for (char *p = sx; *p; p++)
        if (*p == from)
          *p = to;
      return atoi(sx);
  }
  return -1;
}

// TODO make new utils function to insert into a sorted array
// TODO make new utils function to binary search a sorted array

int part1() {
  Op ops[MAX_OPS];
  int nops;
  int nums[MAX_NUMS];
  int nnums = 0;
  int i, j, k; // yes, yes, we're about to do O(n^3), but n is tiny so fuck it
  nops = parse_ops(ops, input);
  for (i = 0; i < nops; i++)
    // check if 1 op produces a new int and insert if does
    for (j = 0; j < nops; j++)
      // check if 2 ops produce a new int and insert if does
      for (k = 0; k < nops; k++) {
        // check if 3 ops produce a new int and insert if does
      }
  return 0;
}

int part2() {
  return 0;
}

int main() {
  nlines = readall(input, lines, MAXINPUT, MAXLINE);
  printf("part1: %d\n", part1());
  printf("part2: %d\n", part2());
  return 0;
}
