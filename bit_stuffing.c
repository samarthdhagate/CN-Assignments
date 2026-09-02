#include <stdio.h>
#include <string.h>

int main() {
  char data[100], result[200];
  int i, j = 0, count = 0;

  printf("Data: ");
  scanf("%s", data);

  // Start flag
  strcpy(result, "01111110");
  j = 8;

  for (i = 0; data[i] != '\0'; i++) {
    result[j++] = data[i];

    if (data[i] == '1') {
      count++;
      if (count == 5) {
        result[j++] = '0';
        count = 0;
      }
    } else {
      count = 0;
    }
  }

  // End flag
  result[j] = '\0';
  strcat(result, "01111110");

  printf("Stuffed: %s\n", result);

  return 0;
}
