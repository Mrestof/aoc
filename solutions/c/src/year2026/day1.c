#include <stdio.h>
#include <stdlib.h>

#include "myutils.h"

#define MAXLINE 5
#define MAXLINES 5000
#define MAXINPUT (MAXLINE*MAXLINES)
char input[MAXINPUT] = {0};
char *lines[MAXLINES];
int nlines = 0;

int part1() {
  int id;
  int id_cnt[1000] = {0};
  int top_ids[3] = {0};
  int i, j;
  bool is_in_top;
  for (i = 0; i < nlines; i++) {
    id = atoi(lines[i]);
    id_cnt[id]++;
    is_in_top = false;
    for (j = 0; j < 3; j++)
      if (id == top_ids[j])
        is_in_top = true;
    if (is_in_top)
      continue;
    for (j = 0; j < 3; j++) {
      if (id_cnt[id] > id_cnt[top_ids[j]]) {
        top_ids[j] = id;
        break;
      }
    }
  }
  return top_ids[0] * top_ids[1] * top_ids[2];
}

int part2() {
  int id_cnt[1000] = {0};
  int ids[1000] = {0};
  int nids = 0;
  int bot_ids[3] = {0};
  int imi; // index of max id in `bot_ids`
  int i;
  for (i = 0; i < nlines; i++)
    id_cnt[atoi(lines[i])]++;
  for (i = 0; i < 1000; i++)
    if (id_cnt[i] > 0)
      ids[nids++] = i;
  for (i = 0; i < 3; i++)
    bot_ids[i] = ids[i];
  imi = max3(id_cnt[bot_ids[0]], id_cnt[bot_ids[1]], id_cnt[bot_ids[2]]);
  for (i = 3; i < nids; i++) {
    if (id_cnt[bot_ids[imi]] > id_cnt[ids[i]]) {
      bot_ids[imi] = ids[i];
      imi = max3(id_cnt[bot_ids[0]], id_cnt[bot_ids[1]], id_cnt[bot_ids[2]]);
    }
  }
  return bot_ids[0] * bot_ids[1] * bot_ids[2];
}

int main() {
  nlines = readall(input, lines, MAXINPUT, MAXLINE);
  printf("part1: %d\n", part1());
  printf("part2: %d\n", part2());
  return 0;
}
