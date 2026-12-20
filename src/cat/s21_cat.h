#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

typedef struct {
    int b;
    int e;
    int n;
    int s;
    int t;
    int v;
} opt;

void print_v(int c);
void print_file(const char *argv, const opt *flags);
void parser_flags(int argc, char *argv[], opt *flags);

#endif
