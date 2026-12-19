#include <stdarg.h>
#include <stdio.h>

void sum(int *result, int count, ...) {
  va_list args;

  va_start(args, count);

  for (int i = 0; i < count; i++) {
    *result = va_arg(args, int);
  }

  va_end(args);
}

int main() {
  int result = 0;
  sum(&result, 5, 1, 2, 3, 4, 5);
  printf("Result: %d\n", result);
  return 0;
}
