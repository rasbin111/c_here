#include <math.h>
#include <stdio.h>

int get_parity_bit_size(int num_bits) {
  int pb_size = 0;

  while ((1 << pb_size) < num_bits + pb_size + 1) {
    pb_size++;
  }

  return pb_size;
}

int num_digits(int number) {
  if (number == 0)
    return 1;

  int count = 0;

  while (number != 0) {
    number /= 2;
    count++;
  }

  return count;
}

void position_parity_bits(int *positions, int size) {
  for (int i = 0; i < size; i++) {
    positions[i] = pow(2, i);
  }
}

void print_array(int *arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int i_in(int *arr, int size, int num) {
  for (int i = 0; i < size; i++) {
    if (arr[i] == num)
      return 1;
  }

  return 0;
}

void code_creation(int *number, int num_bits, int *message) {

  int size_parity_bits = get_parity_bit_size(num_bits);
  int message_size = num_bits + size_parity_bits;

  int parity_positions[size_parity_bits];

  position_parity_bits(parity_positions, size_parity_bits);

  int data_pos = 0;

  // Step 1: Insert data bits in descending positions
  for (int i = 0; i < message_size; i++) {

    int position = message_size - i;

    if (i_in(parity_positions, size_parity_bits, position)) {
      message[i] = 0;
    } else {
      message[i] = number[data_pos++];
    }
  }

  print_array(message, message_size);

  // Step 2: Calculate parity bits
  for (int i = 0; i < size_parity_bits; i++) {

    int parity_position = parity_positions[i];
    int parity = 0;

    for (int j = 0; j < message_size; j++) {

      int position = message_size - j;

      if (position & parity_position) {
        parity ^= message[j];
      }
    }

    // Insert parity bit
    message[message_size - parity_position] = parity;
  }
}

// Detect and correct single-bit errors
int check_hamming_code(int *message, int message_size) {

  int size_parity_bits = 0;

  // Calculate number of parity bits from total code length
  while ((1 << size_parity_bits) <= message_size) {
    size_parity_bits++;
  }

  int syndrome = 0;

  // Step 1: Calculate syndrome
  for (int i = 0; i < size_parity_bits; i++) {

    int parity_position = 1 << i;
    int parity = 0;

    for (int j = 0; j < message_size; j++) {

      int position = message_size - j;

      if (position & parity_position) {
        parity ^= message[j];
      }
    }

    if (parity == 1) {
      syndrome |= parity_position;
    }
  }

  // Step 2: Check syndrome
  if (syndrome == 0) {
    printf("No error detected!\n");
    return 0;
  }

  if (syndrome > message_size) {
    printf("Invalid syndrome! Cannot correct.\n");
    return -1;
  }

  printf("Error detected at position: %d\n", syndrome);

  // Step 3: Correct the error
  int error_index = message_size - syndrome;

  message[error_index] ^= 1;

  printf("Error corrected!\n");

  return syndrome;
}

int main(void) {

  // Original data
  int a[] = {1, 1, 1, 1};

  int size = sizeof(a) / sizeof(a[0]);

  int parity_size = get_parity_bit_size(size);
  int message_size = size + parity_size;

  int message[message_size];

  // Generate Hamming code
  printf("Original data: ");
  print_array(a, size);

  code_creation(a, size, message);

  printf("\nGenerated Hamming code: ");
  print_array(message, message_size);

  /*
    // Simulate transmission error at Hamming position 5
    int error_position = 5;
    message[message_size - error_position] ^= 1;

    printf("\nReceived Hamming code: ");
    print_array(message, message_size);

    // Detect and correct error
    check_hamming_code(message, message_size);

    printf("\nCorrected Hamming code: ");
    print_array(message, message_size);
  */

  return 0;
}
