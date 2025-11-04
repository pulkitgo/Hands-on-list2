/*
============================================================================
Name : 32b

Author : Pulkit Goyal

Description : Write a program to implement semaphore to protect any critical section. Rewrite the ticket number creation program using semaphore

Date:30 Sep,2025

Output: 
    Process 55948 read ticket number: 1001
    Process 55948 new ticket number: 1002
    ./32
    Process 55948 read ticket number: 1002
    Process 55948 new ticket number: 1003
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

void sem_wait(int semid) {
    struct sembuf sb = {0, -1, 0};
    semop(semid, &sb, 1);
}

void sem_signal(int semid) {
    struct sembuf sb = {0, 1, 0};
    semop(semid, &sb, 1);
}

int main() {
    FILE *file;
    int ticket_number, new_ticket;
    key_t key;
    int semid;
    union semun arg;
    
    key = ftok("ticket.txt", 65);
    semid = semget(key, 1, 0666 | IPC_CREAT);
    
    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);
    
    printf("Process %d acquiring write lock...\n", getpid());
    sem_wait(semid);
    
    file = fopen("ticket.txt", "r");
    if (file == NULL) {
        perror("File opening failed");
        sem_signal(semid);
        return 1;
    }
    
    fscanf(file, "%d", &ticket_number);
    fclose(file);
    
    printf("Process %d read ticket number: %d\n", getpid(), ticket_number);
    
    new_ticket = ticket_number + 1;
    
    file = fopen("ticket.txt", "w");
    fprintf(file, "%d", new_ticket);
    fclose(file);
    
    printf("Process %d new ticket number: %d\n", getpid(), new_ticket);
    getchar();
    sem_signal(semid);
    printf("Process %d released write lock\n", getpid());
    
    return 0;
}