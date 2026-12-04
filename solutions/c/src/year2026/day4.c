#include <stdio.h>
#include <string.h>

#include "myutils.h"

#define MAXLINE 20
#define MAXLINES 5000
#define MAXINPUT (MAXLINE*MAXLINES)
char input[MAXINPUT] = {0};
char *lines[MAXLINES];
int nlines = 0;

int part1() {
  int answer = 0;
  int winsize, winshift;
  int nline;
  int i;
  int linelen;
  char *line;
  char pattern[MAXLINE];
  char instr;
  for (nline = 0; nline < nlines; nline++) {
    line = lines[nline];
    linelen = strlen(line);
    for (winsize = 1; winsize <= linelen; winsize++) {
      for (i = 0; i < winsize; i++)
        pattern[i] = '\0';
      for (winshift = 0; winshift < linelen; winshift += winsize) {
        for (i = 0; i < winsize && (instr = line[winshift + i]); i++) {
          if (instr != '?') {
            if (pattern[i] == '\0')
              pattern[i] = instr;
            else if (pattern[i] != instr)
              goto bwinsize; // continue to next window size
          }
        }
      }
      // if winshift loop finished, the pattern is suitable
      answer += winsize;
      break;
bwinsize:
      ;
    }
  }
  return answer;
}

int part2() {
  int winsize, winshift;
  int i;
  char full_barcode[MAXINPUT];
  int barcode_len;
  char pattern[MAXINPUT];
  char instr;
  for (i = barcode_len = 0; ; barcode_len++) {
    if (input[barcode_len + i] == '\0') {
      i++;
      if (i >= nlines)
        break;
    }
    full_barcode[barcode_len] = input[barcode_len + i];
  }
  full_barcode[barcode_len] = '\0';
  for (winsize = 1; winsize <= barcode_len; winsize++) {
    for (i = 0; i < winsize; i++)
      pattern[i] = '\0';
    for (winshift = 0; winshift < barcode_len; winshift += winsize) {
      for (i = 0; i < winsize && (instr = full_barcode[winshift + i]); i++) {
        if (instr == '\n')
          instr = full_barcode[winshift + i++];
        if (instr != '?') {
          if (pattern[i] == '\0')
            pattern[i] = instr;
          else if (pattern[i] != instr)
            goto bwinsize; // continue to next window size
        }
      }
    }
    // if winshift loop finished, the pattern is suitable
    return winsize;
bwinsize:
    ;
  }
  return -1;
}

int main() {
  nlines = readall(input, lines, MAXINPUT, MAXLINE);
  printf("part1: %d\n", part1());
  printf("part2: %d\n", part2());
  return 0;
}
