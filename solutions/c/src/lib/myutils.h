#ifndef MYUTILS_H
#define MYUTILS_H

#include <stdbool.h>

typedef long long ll;

bool is_prime(long a);

int min3(int a, int b, int c);
int max3(int a, int b, int c);

typedef struct {
  double x, y, z;
} Point;

double distance(Point *p1, Point *p2);

void swap(int *a, int *b);
void swapb(bool *a, bool *b);
void reverse(char s[]);

// find string `s` in array of strings `in` and return its index or -1 if it's
// not in the array
int find_str(const char s[], char *const in[], const int in_len);

int readall(char input[], char *lines[], int lim, int line_lim);
int readline_from_stdin(char s[], int lim);

#endif /* MYUTILS_H */
