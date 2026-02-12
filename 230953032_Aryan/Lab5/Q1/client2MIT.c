#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8882

int main(int argc, char const *argv[]) {
    if (argc < 2) {
        printf("Usage: ./client <message>\n");
        return -1;
    }

    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection Failed\n");
        return -1;
    }

    // Send the string
    send(sock, argv[1], strlen(argv[1]), 0);
    printf("Sent: %s\n", argv[1]);

    // Check if server sends termination
    int valread = read(sock, buffer, 1024);
    if (valread > 0 && strcmp(buffer, "terminate session") == 0) {
        printf("Server: %s. Closing.\n", buffer);
    }

    close(sock);
    return 0;
}