#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 9090

// Structure for Client Request
typedef struct {
    int option;
    char query[50];
} StudentReq;

// Structure for Server Response
typedef struct {
    char info[500];
    int child_pid;
} ServerRes;

// Function to search the text file database
void search_database(StudentReq req, ServerRes *res) {
    FILE *fp = fopen("student_db.txt", "r");
    if (!fp) {
        strcpy(res->info, "Error: Database file (student_db.txt) not found on server.");
        return;
    }

    char line[256];
    int found = 0;
    
    // Database fields
    char r_reg[20], r_name[50], r_addr[100], r_dept[20], r_sem[10], r_sec[5], r_courses[100], r_sub[20], r_marks[10];

    while (fgets(line, sizeof(line), fp)) {
        // Parsing using pipe delimiter
        sscanf(line, "%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%s", 
               r_reg, r_name, r_addr, r_dept, r_sem, r_sec, r_courses, r_sub, r_marks);

        if (req.option == 1 && strcmp(r_reg, req.query) == 0) {
            sprintf(res->info, "Name: %s | Address: %s", r_name, r_addr);
            found = 1;
        } 
        else if (req.option == 2 && strcasecmp(r_name, req.query) == 0) {
            sprintf(res->info, "Dept: %s | Sem: %s | Sec: %s | Courses: %s", r_dept, r_sem, r_sec, r_courses);
            found = 1;
        } 
        else if (req.option == 3 && strcasecmp(r_sub, req.query) == 0) {
            sprintf(res->info, "Subject Marks for %s: %s", r_name, r_marks);
            found = 1;
        }

        if (found) break;
    }

    if (!found) strcpy(res->info, "Record not found in database.");
    fclose(fp);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    // Forcefully attaching socket to the port
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind and Listen
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 5);

    printf("Server started. Listening on port %d...\n", PORT);

    while(1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        
        StudentReq req;
        ServerRes res;
        while(1){
        // Read request from client
        if (read(new_socket, &req, sizeof(req)) > 0) {
            if(req.option==4)
                break;
            // Task requirement: Assign task to respective child process
            pid_t pid = fork();

            if (pid == 0) { // CHILD PROCESS
                close(server_fd); // Child doesn't need the listener
                res.child_pid = getpid();
                
                printf("Child PID %d handling request option %d\n", res.child_pid, req.option);
                
                search_database(req, &res);
                
                write(new_socket, &res, sizeof(res));
                 
            } else { // PARENT PROCESS
                close(new_socket); // Parent doesn't need the communication socket
                waitpid(-1, NULL, WNOHANG); // Clean up zombie processes
            }
        }
    }

    }
    close(new_socket);
    exit(0);
    return 0;
}