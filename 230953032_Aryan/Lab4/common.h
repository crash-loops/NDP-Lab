#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BOOKS 100

typedef struct {
    char title[50];
    char author[50];
    int accession_num;
    int total_pages;
    char publisher[50];
} Book;

typedef struct {
    int choice; // 1: Insert, 2: Delete, 3: Display, 4: Search, 5: Exit
    Book book_data;
    char search_term[50];
} Request;