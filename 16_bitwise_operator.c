#include <stdint.h>
#include <stdio.h>

void print_binary(uint8_t num) {
  for (int i = 7; i >= 0; i--) {
    printf("%d", (num >> i) & 1);
  }
  printf("\n");
}

int main() {
  int a = 0b111;
  int b = 0b111;

  int c = a ^ b;

  int d = a ^ 2;

  int e = 1;

  int s = 0;

  s |= 1;
  s |= 2;
  s |= 5;

  int s2 = 0;
  s2 += 1;
  s2 += 2;
  s2 += 5;

  printf("%d\n", s);
  printf("%d\n", s2);

  print_binary(c);
  print_binary(d);
}
