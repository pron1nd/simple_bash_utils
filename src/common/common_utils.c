#include "common_utils.h"

#include <stdio.h>

void print_error(const char *utility, const char *filename) {
  fprintf(stderr, "%s: %s: No such file or directory\n", utility, filename);
}
