#include "common.h"

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    Request req;
    char buffer[2048];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    while (1) {
        printf("\n1. Insert  2. Delete  3. Display  4. Search  5. Exit\nEnter choice: ");
        scanf("%d", &req.choice);
        getchar(); // consume newline

        if (req.choice == 1) {
            printf("Title: "); gets(req.book_data.title);
            printf("Author: "); gets(req.book_data.author);
            printf("Accession No: "); scanf("%d", &req.book_data.accession_num);
            printf("Pages: "); scanf("%d", &req.book_data.total_pages);
            getchar();
            printf("Publisher: "); gets(req.book_data.publisher);
        } else if (req.choice == 2) {
            printf("Enter Accession No to delete: ");
            scanf("%d", &req.book_data.accession_num);
        } else if (req.choice == 4) {
            printf("Enter Title or Author to search: ");
            gets(req.search_term);
        } else if (req.choice == 5) {
            send(sock, &req, sizeof(req), 0);
            break;
        }

        send(sock, &req, sizeof(req), 0);
        read(sock, buffer, sizeof(buffer));
        printf("\n--- Server Response ---\n%s\n", buffer);
    }

    close(sock);
    return 0;
}