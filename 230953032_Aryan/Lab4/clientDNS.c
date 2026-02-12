#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char hostname[BUFFER_SIZE];
    char buffer[BUFFER_SIZE] = {0};

    // 1 & 2. Create Socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    
    // Convert IP address from text to binary
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    // 3. Connect
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection Failed\n");
        return -1;
    }

    // 4. Prompt and Send
    printf("Enter Hostname to resolve: ");
    scanf("%s", hostname);
    send(sock, hostname, strlen(hostname), 0);

    // 5. Display response
    read(sock, buffer, BUFFER_SIZE);
    printf("DNS Server Response: %s\n", buffer);

    // 6. Terminate
    close(sock);
    return 0;
}