#include <stdio.h>

int main() {
    char data[100], result[200];
    int i, j = 0;

    printf("Data: ");
    fflush(stdout);

    if (scanf("%99s", data) != 1) {
        return 0;
    }

    // Start flag
    result[j++] = 'F';

    for (i = 0; data[i] != '\0'; i++) {
        // Add escape character before F or E
        if (data[i] == 'F' || data[i] == 'E') {
            result[j++] = 'E';
        }
        result[j++] = data[i];
    }

    // End flag
    result[j++] = 'F';
    result[j] = '\0';

    printf("Stuffed: %s\n", result);
    fflush(stdout);

    return 0;
}