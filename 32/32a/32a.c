/*
============================================================================
Name : 32a

Author : Pulkit Goyal

Description : Write a program to implement semaphore to protect any critical section. Rewrite the ticket number creation program using semaphore

Date:30 Sep,2025

Output: Initial ticket number 1000 stored in file
    
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *file;
    int ticket_number = 1000;
    
    file = fopen("ticket.txt", "w");
    if (file == NULL) {
        perror("File opening failed");
        return 1;
    }
    
    fprintf(file, "%d", ticket_number);
    fclose(file);
    
    printf("Initial ticket number %d stored in file\n", ticket_number);
    
    return 0;
}
