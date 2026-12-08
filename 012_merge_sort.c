#include <stdio.h>

#define ARR_LEN 7

void merge(int numbers[], int left, int mid, int right) {
  int n1 = mid - left + 1;
  int n2 = right - mid;

  int left_arr[n1];
  int right_arr[n2];

  for (int i = 0; i < n1; i++) {
    left_arr[i] = numbers[left + i];
  }
  for (int i = 0; i < n2; i++) {
    right_arr[i] = numbers[mid + 1 + i];
  }

  int i = 0, j = 0, k = left;

  while (i < n1 && j < n2) {
    if (left_arr[i] <= right_arr[j]) {
      numbers[k] = left_arr[i];
      i++;
    } else {
      numbers[k] = right_arr[j];
      j++;
    }
    k++;
  }

  while (i < n1) {
    numbers[k] = left_arr[i];
    i++;
    k++;
  }
  while (j < n2) {
    numbers[k] = right_arr[j];
    j++;
    k++;
  }
}

void merge_sort(int numbers[], int left, int right) {
  if (left < right) {
    int mid = (left + right) / 2;
    merge_sort(numbers, left, mid);
    merge_sort(numbers, mid + 1, right);
    merge(numbers, left, mid, right);
  }
}

void print_array(int numbers[]) {
  for (int i = 0; i < ARR_LEN; i++) {
    printf("%d ", numbers[i]);
  }
  printf("\n");
}

int main() {
  int numbers[ARR_LEN] = {2, 1, 3, 6, 7, 2, 10};

  print_array(numbers);
  merge_sort(numbers, 0, ARR_LEN - 1);
  print_array(numbers);

  return 0;
}
