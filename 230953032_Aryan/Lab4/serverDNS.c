#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char ip_found[BUFFER_SIZE];
    FILE *fp;

    // 1 & 2. Create Socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // 3. Bind
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));

    // 4. Listen
    listen(server_fd, 3);
    printf("DNS Server is running on port %d...\n", PORT);

    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);

    // 5 & 6. Receive hostname from client
    read(new_socket, buffer, BUFFER_SIZE);
    printf("Request received for hostname: %s\n", buffer);

    // 7. Check database (text file)
    fp = fopen("dns_db.txt", "r");
    char db_host[100], db_ip[100];
    int found = 0;

    if (fp != NULL) {
        while (fscanf(fp, "%s %s", db_host, db_ip) != EOF) {
            if (strcmp(buffer, db_host) == 0) {
                strcpy(ip_found, db_ip);
                found = 1;
                break;
            }
        }
        fclose(fp);
    }

    // 8. Send response
    if (found) {
        send(new_socket, ip_found, strlen(ip_found), 0);
    } else {
        char *error_msg = "ERROR: Domain not found";
        send(new_socket, error_msg, strlen(error_msg), 0);
    }

    // 9. Stop
    printf("Response sent. Closing server.\n");
    close(new_socket);
    close(server_fd);
    return 0;
}