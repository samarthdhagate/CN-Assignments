#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_SIZE 100

int find_length(char str[]) {
    int i = 0;
    while (str[i] != '\0') i++;
    return i;
}

int is_parity_position(int position) {
    int power = 1;
    for (int i = 0; i < 32; i++) {
        if (position > 0 && power == position) return 1;
        else power = power * 2;
    }
    return 0;
}

int calculate_parity_bits(int data_bits) {
    int parity_bits = 0;
    for (int r = 0; r <= 20; r++) {
        int capacity = 1;
        for (int j = 0; j < r; j++) capacity = capacity * 2;
        if (capacity < data_bits + r + 1) continue;
        else {
            parity_bits = r;
            break;
        }
    }
    return parity_bits;
}


void calculate_parity(int *hamming, int total_bits, int parity_position) {
    int count = 0;

    for (int i = 1; i <= total_bits; i++) {
        if (parity_position == 1) {
            if (i % 2 == 1 && hamming[i] == 1)
                count++;
        }
        else if (parity_position == 2) {
            if ((i == 2 || i == 3 || i == 6 || i == 7 ||
                 i == 10 || i == 11 || i == 14 || i == 15) &&
                 hamming[i] == 1)
                count++;
        }
        else if (parity_position == 4) {
            if ((i >= 4 && i <= 7 || i >= 12 && i <= 15) &&
                 hamming[i] == 1)
                count++;
        }
        else if (parity_position == 8) {
            if (i >= 8 && i <= 15 && hamming[i] == 1)
                count++;
        }
        else if (parity_position == 16) {
            if (i >= 16 && i <= 17 && hamming[i] == 1)
                count++;
        }
    }

    if (count % 2 == 0)
        hamming[parity_position] = 0;
    else
        hamming[parity_position] = 1;
}

/* Positions are shown highest -> lowest (left to right), as in the notebook */
void print_hamming(int *hamming, int total_bits) {
    printf("\nPosition : ");
    for (int i = total_bits; i >= 1; i--) printf("%d ", i);
    printf("\nHamming  : ");
    for (int i = total_bits; i >= 1; i--) printf("%d ", hamming[i]);
    printf("\n");
}

/* Leftmost character = highest position, rightmost character = position 1 */
void array_to_string(int *hamming, int total_bits, char result[]) {
    for (int i = 1; i <= total_bits; i++) result[total_bits - i] = hamming[i] + '0';
    result[total_bits] = '\0';
}

int main() {
    int sockfd;
    struct sockaddr_in receiver_address;
    char input[MAX_SIZE], final_data[MAX_SIZE];
    int data_bits, parity_bits, total_bits;

    printf("Enter binary data: ");
    scanf("%99s", input);

    data_bits = find_length(input);

    for (int i = 0; i < data_bits; i++) {
        if (input[i] != '0' && input[i] != '1') {
            printf("Invalid binary data.\n");
            return 1;
        }
    }

    int *arr = malloc((data_bits + 1) * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    /* Data is numbered from the left: first input bit = highest data bit (D7 ... D1).
       arr[1] holds D1 (last input bit), arr[data_bits] holds the first input bit. */
    for (int i = 1; i <= data_bits; i++) arr[i] = input[data_bits - i] - '0';

    parity_bits = calculate_parity_bits(data_bits);
    total_bits = data_bits + parity_bits;

    printf("\nData bits = %d", data_bits);
    printf("\nParity bits = %d", parity_bits);
    printf("\nTotal bits = %d\n", total_bits);

    int *temp = realloc(arr, (total_bits + 1) * sizeof(int));
    if (temp == NULL) {
        printf("Memory reallocation failed.\n");
        free(arr);
        return 1;
    }
    arr = temp;

    int data_index = data_bits;
    for (int position = total_bits; position >= 1; position--) {
        if (is_parity_position(position)) {
            arr[position] = 0;
        } else {
            arr[position] = arr[data_index];
            data_index--;
        }
    }

    printf("\nAfter shifting data (parity slots = 0):");
    print_hamming(arr, total_bits);

    for (int i = 0; i < parity_bits; i++) {
        int parity_position = 1;
        for (int j = 0; j < i; j++) parity_position = parity_position * 2;
        calculate_parity(arr, total_bits, parity_position);
    }

    printf("\nFinal Hamming Code:");
    print_hamming(arr, total_bits);

    array_to_string(arr, total_bits, final_data);
    printf("\nFinal Hamming code = %s\n", final_data);

    int error_position;
    printf("\nEnter bit position to alter (0 for no error): ");
    scanf("%d", &error_position);

    if (error_position < 0 || error_position > total_bits) {
        printf("Invalid position.\n");
        free(arr);
        return 1;
    }

    if (error_position != 0) {
        arr[error_position] = !arr[error_position];
        printf("\nBit at position %d altered.", error_position);
        array_to_string(arr, total_bits, final_data);
        printf("\nHamming code after alteration = %s\n", final_data);
    } else {
        printf("\nNo bit altered.\n");
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        free(arr);
        return 1;
    }

    receiver_address.sin_family = AF_INET;
    receiver_address.sin_port = htons(PORT);
    receiver_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    sendto(sockfd, final_data, find_length(final_data) + 1, 0, (struct sockaddr *)&receiver_address, sizeof(receiver_address));

    printf("\nHamming code sent through UDP.\n");

    free(arr);
    close(sockfd);
    return 0;
}