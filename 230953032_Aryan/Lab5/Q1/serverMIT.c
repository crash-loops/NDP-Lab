#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8882
#define MAX_CLIENTS 2

void handle_client(int client_socket, struct sockaddr_in address) {
    char buffer[1024] = {0};
    char addr_str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &address.sin_addr, addr_str, INET_ADDRSTRLEN);
    int port = ntohs(address.sin_port);

    read(client_socket, buffer, 1024);
    printf("Received: \"%s\" from %s:%d\n", buffer, addr_str, port);

    // Append to file
    FILE *fptr = fopen("manipal.txt", "a");
    if (fptr) {
        fprintf(fptr, " %s", buffer);
        fclose(fptr);
    }
    
    close(client_socket);
    exit(0); // Child process terminates
}

int main() {
    int server_fd, new_socket, client_count = 0;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    int active_sockets[3];

    
    FILE *fptr = fopen("manipal.txt", "w");
    fprintf(fptr, "Manipal");
    fclose(fptr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 5);

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        client_count++;

        if (client_count > MAX_CLIENTS) {
            printf("Limit exceeded. Terminating sessions...\n");
            send(new_socket, "terminate session", 17, 0);
            // In a real scenario, you'd track and signal all active sockets here
            break; 
        }

        active_sockets[client_count-1] = new_socket;

        if (fork() == 0) {
            close(server_fd);
            handle_client(new_socket, address);
        }

        // Wait for two clients to finish, then display result
        if (client_count == MAX_CLIENTS) {
            sleep(1); // Small delay to ensure files are written
            char final_str[100];
            fptr = fopen("manipal.txt", "r");
            fgets(final_str, 100, fptr);
            printf("\nFinal Result: %s\n", final_str);
            fclose(fptr);
        }
    }

    close(server_fd);
    return 0;
}