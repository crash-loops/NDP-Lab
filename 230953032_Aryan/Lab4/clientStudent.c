#include "student.h"

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    StudentReq req;
    ServerRes res;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection failed\n");
        return -1;
    }

    while(1){
    printf("1. Reg Number\n2. Student Name\n3. Subject Code\nChoose option: ");
    scanf("%d", &req.option);
    getchar();
    if(req.option == 4)
        break; 

    printf("Enter the details to search: ");
    fgets(req.query, 50, stdin);
    req.query[strcspn(req.query, "\n")] = 0; // Remove trailing newline

    // Send request to server
    write(sock, &req, sizeof(req));
    

    // Receive result
    if (read(sock, &res, sizeof(res)) > 0) {
        printf("\n--- Server Response ---\n");
        printf("Processed by Child PID: %d\n", res.child_pid);
        printf("Details: %s\n", res.info);
    }
}
    close(sock);
    return 0;
}