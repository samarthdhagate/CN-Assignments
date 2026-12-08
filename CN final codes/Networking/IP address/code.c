
#include <stdio.h>

int main() {
    char ip[50], extra;
    int a, b, c, d;
    int NID, HID, class_no;
    long long networks, hosts;
    long long power;
    char DBA[20];

    printf("Enter IPv4 address: ");
    scanf("%49s", ip);

    /* Validate IPv4 address */
    if (sscanf(ip, "%d.%d.%d.%d%c",
               &a, &b, &c, &d, &extra) != 4 ||
        a < 0 || a > 255 ||
        b < 0 || b > 255 ||
        c < 0 || c > 255 ||
        d < 0 || d > 255) {
        printf("Invalid IP address\n");
        return 0;
    }

    /* Identify class */
    if (a >= 1 && a <= 126) {
        class_no = 1;
        NID = 8;
        HID = 24;

        networks = 126;
        power = 1;
        for (int i = 0; i < HID; i++)
            power = power * 2;
        hosts = power - 2;

        sprintf(DBA, "%d.255.255.255", a);
    }
    else if (a >= 128 && a <= 191) {
        class_no = 2;
        NID = 16;
        HID = 16;

        power = 1;
        for (int i = 0; i < 14; i++)
            power = power * 2;
        networks = power;

        power = 1;
        for (int i = 0; i < HID; i++)
            power = power * 2;
        hosts = power - 2;

        sprintf(DBA, "%d.%d.255.255", a, b);
    }
    else if (a >= 192 && a <= 223) {
        class_no = 3;
        NID = 24;
        HID = 8;

        power = 1;
        for (int i = 0; i < 21; i++)
            power = power * 2;
        networks = power;

        power = 1;
        for (int i = 0; i < HID; i++)
            power = power * 2;
        hosts = power - 2;

        sprintf(DBA, "%d.%d.%d.255", a, b, c);
    }
    else if (a >= 224 && a <= 239) {
        class_no = 4;
        NID = -1;
        HID = -1;
        networks = -1;
        hosts = -1;
        sprintf(DBA, "N/A");
    }
    else if (a >= 240 && a <= 255) {
        class_no = 5;
        NID = -1;
        HID = -1;
        networks = -1;
        hosts = -1;
        sprintf(DBA, "N/A");
    }
    else {
        printf("Reserved IP address\n");
        return 0;
    }

    /* Display only the required output */
    printf("\nClass: %c\n",
           class_no == 1 ? 'A' :
           class_no == 2 ? 'B' :
           class_no == 3 ? 'C' :
           class_no == 4 ? 'D' : 'E');

    if (class_no <= 3) {
        printf("NID: %d\n", NID);
        printf("HID: %d\n", HID);
        printf("No of networks: %lld\n", networks);
        printf("No of hosts/network: %lld\n", hosts);
    }
    else {
        printf("NID: N/A\n");
        printf("HID: N/A\n");
        printf("No of networks: N/A\n");
        printf("No of hosts/network: N/A\n");
    }

    printf("LBA: 255.255.255.255\n");
    printf("DBA: %s\n", DBA);

    return 0;
}
