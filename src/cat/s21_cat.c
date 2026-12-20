#include "s21_cat.h"

#include "../common/common_utils.h"

int main(int argc, char *argv[]) {
  opt flags = {0};
  parser_flags(argc, argv, &flags);
  for (int i = optind; i < argc; ++i) {
    print_file(argv[i], &flags);
  }
  return 0;
}

void print_v(int c) {
  if ((c < 32 || c == 127) && c != '\n' && c != '\t') {
    if (c == 127)
      printf("^?");
    else
      printf("^%c", c + 64);
  } else {
    putchar(c);
  }
}

void print_file(const char *argv, const opt *flags) {
  FILE *file = fopen(argv, "r");
  if (file == 0) {
    print_error("s21_cat", argv);
    return;
  }
  int current_char;
  int last_char = '\n';
  int empty_lines_count = 0;
  int lines_count = 1;

  while ((current_char = fgetc(file)) != EOF) {
    if (flags->s && last_char == '\n' && current_char == '\n') {
      empty_lines_count++;
      if (empty_lines_count > 1) continue;
    } else {
      empty_lines_count = 0;
    }
    if (last_char == '\n') {
      if (flags->b) {
        if (current_char != '\n') {
          printf("%6d\t", lines_count++);
        }
      } else if (flags->n) {
        printf("%6d\t", lines_count++);
      }
    }
    if (flags->e && current_char == '\n') {
      printf("$");
    }
    if (flags->t && current_char == '\t') {
      printf("^I");
    } else if (flags->v) {
      print_v(current_char);
    } else {
      putchar(current_char);
    }
    last_char = current_char;
  }
  if (flags->e && last_char != '\n' && last_char != -1) {
    printf("$");
  }
  fclose(file);
}

void parser_flags(int argc, char *argv[], opt *flags) {
  int opt;
  struct option long_options[] = {{"number-nonblank", no_argument, 0, 'b'},
                                  {"number", no_argument, 0, 'n'},
                                  {"squeeze-blank", no_argument, 0, 's'},
                                  {0, 0, 0, 0}};

  while ((opt = getopt_long(argc, argv, "beEnstTv", long_options, 0)) != -1) {
    switch (opt) {
      case 'b':
        flags->b = 1;
        break;
      case 'e':
        flags->e = 1;
        flags->v = 1;
        break;
      case 'E':
        flags->e = 1;
        break;
      case 'n':
        flags->n = 1;
        break;
      case 's':
        flags->s = 1;
        break;
      case 't':
        flags->t = 1;
        flags->v = 1;
        break;
      case 'T':
        flags->t = 1;
        break;
      case 'v':
        flags->v = 1;
        break;
      case '?':
        exit(1);
    }
  }
  if (flags->b) {
    flags->n = 0;
  }
}
