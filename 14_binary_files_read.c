#include <stdio.h>

int main() {
  FILE *fp;

  unsigned char c;

  fp = fopen("output.bin", "rb");

  while (fread(&c, sizeof(char), 1, fp) > 0) {
    printf("%d\n", c);
  }
  printf("%d\n", EOF);

  fclose(fp);
}
