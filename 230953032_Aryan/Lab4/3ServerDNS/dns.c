#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define DNS_PORT 5555

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};

   
    char *domains[] = {"serverA.com", "serverB.com"};
    char *ip_ports[] = {"127.0.0.1:8881", "127.0.0.1:8882"}; 

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(DNS_PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    listen(server_fd, 3);
    printf("DNS Server listening on port %d...\n", DNS_PORT);

    while(1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        
        memset(buffer, 0, 1024);
        int valread = read(new_socket, buffer, 1024);
        if (valread > 0) {
            buffer[valread] = '\0';
            printf("Query received for: %s\n", buffer);

            char *response = "0.0.0.0:0"; // Default if not found
            
            if(strcmp(buffer, domains[0]) == 0) {
                response = ip_ports[0];
            } else if(strcmp(buffer, domains[1]) == 0) {
                response = ip_ports[1];
            }

            send(new_socket, response, strlen(response), 0);
            printf("Sent response: %s\n", response);
        }
        close(new_socket);
    }
    return 0;
}