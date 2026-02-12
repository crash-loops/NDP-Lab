#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 9090

typedef struct {
    int option;          // 1, 2, or 3
    char query[50];      // Reg No, Name, or Sub Code
} StudentReq;

typedef struct {
    char info[500];      // The resulting data string
    int child_pid;       // PID of the process that handled it
} ServerRes;