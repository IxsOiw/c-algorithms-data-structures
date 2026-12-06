#include <stdio.h>
#include <string.h>

int main(int argc, const char *argv[]) {

  if (argc != 2) {
    fprintf(stderr, "Pouzitie: %s number\n", argv[0]);
    return 1;
  }

  const char *nums = argv[1];
  size_t len = strlen(nums);

  if (len < 2 || len > 32) {
    fprintf(stderr, "Error: 2 - 32 \n");
    return 1;
  }

  for (size_t i = 0; i < len; i++) {
    if (nums[i] < '0' || nums[i] > '9') {
      fprintf(stderr, "Error: ASCII \n");
      return 1;
    }
  }

  int sum = 0;
  int double_digit = 0;

  for (int i = (int)len - 1; i >= 0; i--) {
    int c = nums[i] - '0';
    if (double_digit) {
      c *= 2;
      if (c > 9)
        c -= 9;
    }
    sum += c;
    double_digit = !double_digit;
  }

  printf(sum % 10 == 0 ? "OK\n" : "FAIL\n");
  return 0;
}
