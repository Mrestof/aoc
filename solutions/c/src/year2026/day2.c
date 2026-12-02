#include <stdio.h>

#include "myutils.h"

#define MAXLINE 1000
#define MAXLINES 1
#define MAXINPUT (MAXLINE*MAXLINES)
char input[MAXINPUT] = {0};
char *lines[MAXLINES];
int nlines = 0;

static const char WPS[] = "roygbv";
#define WPC 6

char get_next_waypoint() {
  static const char *prev_waypoint = WPS;
  if (prev_waypoint == WPS + WPC - 1)
    prev_waypoint = WPS;
  else
    prev_waypoint++;
  return *prev_waypoint;
}

int part1() {
  int cnt = 0;
  char cur_wp = 'r';
  for (char *next_waypoint = input; *next_waypoint; next_waypoint++) {
    cur_wp = get_next_waypoint();
    cnt++;
    while (cur_wp != *next_waypoint) {
      cur_wp = get_next_waypoint();
      cnt++;
    }
  }
  return cnt;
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
