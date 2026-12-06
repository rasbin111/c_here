
#include <stdio.h>

#define DICT_SIZE 7

typedef struct {
  int keys[DICT_SIZE];
  int values[DICT_SIZE];
  int size;
} dict;

void insert(dict *d1, int key) {
  // Check if key already exists
  for (int i = 0; i < d1->size; i++) {
    if (d1->keys[i] == key) {
      d1->values[i]++;
      return;
    }
  }

  // Insert new key
  if (d1->size < DICT_SIZE) {
    d1->keys[d1->size] = key;
    d1->values[d1->size] = 1;
    d1->size++;
  }
}

void print_dict(dict d1) {
  printf("{\n");

  for (int i = 0; i < d1.size; i++) {
    printf("  %d : %d,\n", d1.keys[i], d1.values[i]);
  }

  printf("}\n");
}

int main() {
  int a[] = {1, 2, 1, 2, 3, 4, 1, 5, 5, 3, 3, 1};
  int len_arr = sizeof(a) / sizeof(a[0]);

  dict d1 = {.keys = {0}, .values = {0}, .size = 0};

  for (int i = 0; i < len_arr; i++) {
    insert(&d1, a[i]);
  }

  print_dict(d1);

  return 0;
}
