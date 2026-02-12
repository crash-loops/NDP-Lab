#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define DNS_SERVER_PORT 5555

void die(char *s) {
    perror(s);
    exit(1);
}

int main() {
    int sock;
    struct sockaddr_in dns_addr, target_addr;
    char buffer[1024] = {0};
    char domain_input[100];
    
    // Variables to hold the parsed information from DNS
    char resolved_ip[100] = {0};
    int resolved_port = 0;

    printf("Enter Domain Name (e.g., serverA.com or serverB.com): ");
    if (scanf("%99s", domain_input) != 1) return 0;

    // --- PHASE 1: DNS RESOLUTION ---
    printf("Connecting to DNS Server on port %d...\n", DNS_SERVER_PORT);
    
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) 
        die("Socket creation failed");

    dns_addr.sin_family = AF_INET;
    dns_addr.sin_port = htons(DNS_SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &dns_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&dns_addr, sizeof(dns_addr)) < 0)
        die("Connection to DNS failed. Ensure dns_server is running.");

    // Send the domain name to DNS server
    send(sock, domain_input, strlen(domain_input), 0);
    
    // Receive the "IP:PORT" string (e.g., "127.0.0.1:8082")
    int valread = read(sock, buffer, 1024);
    if (valread <= 0) {
        printf("Error: No data received from DNS.\n");
        close(sock);
        return -1;
    }
    buffer[valread] = '\0'; // Null-terminate the string
    close(sock); // Disconnect from DNS

    // Check if DNS found the domain
    if (strcmp(buffer, "0.0.0.0:0") == 0) {
        printf("DNS Error: Domain not found.\n");
        return -1;
    }

    // --- PHASE 2: PARSING THE RESPONSE ---
   
    if (sscanf(buffer, "%[^:]:%d", resolved_ip, &resolved_port) != 2) {
        printf("Error parsing DNS response: %s\n", buffer);
        return -1;
    }

    printf("DNS success! Redirecting to %s on Port %d\n", resolved_ip, resolved_port);

    // --- PHASE 3: CONNECT TO THE REDIRECTED SERVER ---
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) 
        die("Socket creation failed");

    target_addr.sin_family = AF_INET;
    target_addr.sin_port = htons(resolved_port); 
    inet_pton(AF_INET, resolved_ip, &target_addr.sin_addr); 

    printf("Attempting to connect to the actual server...\n");
    if (connect(sock, (struct sockaddr *)&target_addr, sizeof(target_addr)) < 0)
        die("Connection to the target server failed");

    
    memset(buffer, 0, 1024);
    read(sock, buffer, 1024);
    printf("\n[SERVER RESPONSE]: %s\n", buffer);

    close(sock);
    printf("\nSession completed. Connection closed.\n");

    return 0;
}