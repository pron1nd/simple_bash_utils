#ifndef SRC_GREP_S21_GREP_H_
#define SRC_GREP_S21_GREP_H_

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <regex.h>
#include <string.h>

#define MAX_PATTERN_SIZE 4096

typedef struct {
  int e;
  int i;
  int v;
  int c;
  int l;
  int n;
  char pattern[MAX_PATTERN_SIZE];
} grep_opt;

void parser_flags(int argc, char *argv[], grep_opt *f);
void print_file(grep_opt f, const char *path, int multi_file, regex_t *regex);
void print_match(grep_opt f, const char *line, int line_count, const char *path, int multi_file);

#endif 
