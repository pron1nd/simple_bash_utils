#include "s21_grep.h"

#include "../common/common_utils.h"

int main(int argc, char *argv[]) {
  int exit_code = 0;
  grep_opt f = {0};
  parser_flags(argc, argv, &f);

  if (!f.e && optind < argc) {
    strncpy(f.pattern, argv[optind], MAX_PATTERN_SIZE - 1);
    f.pattern[MAX_PATTERN_SIZE - 1] = '\0';
    optind++;
  }

  int file_count = argc - optind;
  int multi_file = (file_count > 1);

  if (file_count > 0) {
    regex_t regex;
    int cflags = REG_EXTENDED;
    if (f.i) {
      cflags |= REG_ICASE;
    }

    if (regcomp(&regex, f.pattern, cflags) != 0) {
      fprintf(stderr, "s21_grep: regular expression compilation failed\n");
      exit_code = 1;
    } else {
      for (int i = optind; i < argc; i++) {
        print_file(f, argv[i], multi_file, &regex);
      }
      regfree(&regex);
    }
  }

  return exit_code;
}

void print_file(grep_opt f, const char *path, int multi_file, regex_t *regex) {
  FILE *file = fopen(path, "r");
  if (!file) {
    print_error("s21_grep", path);
  } else {
    char *line = 0;
    size_t len = 0;
    int line_count = 0;
    int matches = 0;
    ssize_t read;

    while ((read = getline(&line, &len, file)) != -1) {
      line_count++;
      int success = regexec(regex, line, 0, 0, 0);
      int is_match = (success == 0 && !f.v) || (success == REG_NOMATCH && f.v);

      if (is_match) {
        matches++;
        if (!f.c && !f.l) {
          print_match(f, line, line_count, path, multi_file);
        }
      }
    }

    if (f.l) {
      if (matches > 0) {
        printf("%s\n", path);
      } else if (f.c) {
        if (multi_file) {
          printf("%s:", path);
        }
        printf("0\n");
      }
    } else if (f.c) {
      if (multi_file) {
        printf("%s:", path);
      }
      printf("%d\n", matches);
    }

    free(line);
    fclose(file);
  }
}

void print_match(grep_opt f, const char *line, int line_count, const char *path,
                 int multi_file) {
  if (multi_file) {
    printf("%s:", path);
  }
  if (f.n) {
    printf("%d:", line_count);
  }
  printf("%s", line);

  size_t length = strlen(line);
  if (length > 0 && line[length - 1] != '\n') {
    printf("\n");
  }
}

void parser_flags(int argc, char **argv, grep_opt *f) {
  int opt;
  while ((opt = getopt(argc, argv, "e:ivcln")) != -1) {
    switch (opt) {
      case 'e':
        if (f->e) {
          strncat(f->pattern, "|", MAX_PATTERN_SIZE - strlen(f->pattern) - 1);
        }
        strncat(f->pattern, optarg, MAX_PATTERN_SIZE - strlen(f->pattern) - 1);
        f->e = 1;
        break;
      case 'i':
        f->i = REG_ICASE;
        break;
      case 'v':
        f->v = 1;
        break;
      case 'c':
        f->c = 1;
        break;
      case 'l':
        f->l = 1;
        break;
      case 'n':
        f->n = 1;
        break;
      default:
        break;
    }
  }
}