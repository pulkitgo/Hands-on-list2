/*
============================================================================
Name : 32

Author : Pulkit Goyal

Description : Write a program to create a both semaphore and initialize value to the semaphore.

Date:30 Sep,2025

Output:
    Semaphore created and initialized
    Process 55371 entering critical section
    Process 55371 in critical section - working...
    Process 55371 leaving critical section
    Process 55372 entering critical section
    Process 55372 in critical section - working...
    Process 55372 leaving critical section
    Process 55373 entering critical section
    Process 55373 in critical section - working...
    Process 55373 leaving critical section
    All processes completed, semaphore removed
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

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

void critical_section(int process_id) {
    printf("Process %d entering critical section\n", process_id);
    sleep(2);
    printf("Process %d in critical section - working...\n", process_id);
    sleep(1);
    printf("Process %d leaving critical section\n", process_id);
}

int main() {
    key_t key;
    int semid;
    union semun arg;
    pid_t pid;
    
    key = ftok(".", 65);
    semid = semget(key, 1, 0666 | IPC_CREAT);
    
    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);
    
    printf("Semaphore created and initialized\n");
    
    for (int i = 0; i < 3; i++) {
        pid = fork();
        if (pid == 0) {
            sem_wait(semid);
            critical_section(getpid());
            sem_signal(semid);
            exit(0);
        }
    }
    
    for (int i = 0; i < 3; i++) {
        wait(NULL);
    }
    
    semctl(semid, 0, IPC_RMID);
    printf("All processes completed, semaphore removed\n");
    
    return 0;
}
