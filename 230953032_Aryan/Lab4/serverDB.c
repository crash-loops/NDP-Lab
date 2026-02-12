#include "common.h"

void handle_client(int client_socket) {
    Request req;
    char buffer[2048];
    FILE *fp;

    while (read(client_socket, &req, sizeof(req)) > 0) {
        memset(buffer, 0, sizeof(buffer));

        if (req.choice == 1) { // Insert
            fp = fopen("books.dat", "ab");
            fwrite(&req.book_data, sizeof(Book), 1, fp);
            fclose(fp);
            strcpy(buffer, "Book added successfully!");
        } 
        else if (req.choice == 2) { // Delete by Accession Number
            FILE *temp = fopen("temp.dat", "wb");
            fp = fopen("books.dat", "rb");
            Book b;
            int found = 0;
            while (fread(&b, sizeof(Book), 1, fp)) {
                if (b.accession_num != req.book_data.accession_num)
                    fwrite(&b, sizeof(Book), 1, temp);
                else found = 1;
            }
            fclose(fp); fclose(temp);
            remove("books.dat"); rename("temp.dat", "books.dat");
            strcpy(buffer, found ? "Book deleted." : "Book not found.");
        }
        else if (req.choice == 3) { // Display All
            fp = fopen("books.dat", "rb");
            Book b;
            char line[150];
            while (fread(&b, sizeof(Book), 1, fp)) {
                sprintf(line, "Title: %s | Author: %s | Acc: %d\n", b.title, b.author, b.accession_num);
                strcat(buffer, line);
            }
            if (strlen(buffer) == 0) strcpy(buffer, "No books found.");
            fclose(fp);
        }
        else if (req.choice == 4) { // Search
            fp = fopen("books.dat", "rb");
            Book b;
            int found = 0;
            while (fread(&b, sizeof(Book), 1, fp)) {
                if (strcasecmp(b.title, req.search_term) == 0 || strcasecmp(b.author, req.search_term) == 0) {
                    char line[150];
                    sprintf(line, "Match: %s by %s (%d pages)\n", b.title, b.author, b.total_pages);
                    strcat(buffer, line);
                    found = 1;
                }
            }
            if (!found) strcpy(buffer, "No matching records found.");
            fclose(fp);
        }
        
        send(client_socket, buffer, sizeof(buffer), 0);
        if (req.choice == 5) break;
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);
    
    printf("Server listening on port %d...\n", PORT);
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
    handle_client(new_socket);
    
    close(server_fd);
    return 0;
}