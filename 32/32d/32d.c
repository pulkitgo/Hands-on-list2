/*
============================================================================
Name : 32d

Author : Pulkit Goyal

Description : Write a program to implement semaphore to protect any critical section. remove the created semaphore
Date:30 Sep,2025

Output: 
    Semaphore created with ID: 6
    Creating 4 processes to access critical section
    Process 1 requesting entry to critical section...
    Process 1 entered critical section
    Process 1 working in critical section...
    Process 2 requesting entry to critical section...
    Process 3 requesting entry to critical section...
    Process 4 requesting entry to critical section...
    Process 1 completed work in critical section
    Process 1 exited critical section
    Process 2 entered critical section
    Process 2 working in critical section...
    Process 2 completed work in critical section
    Process 2 exited critical section
    Process 3 entered critical section
    Process 3 working in critical section...
    Process 3 completed work in critical section
    Process 3 exited critical section
    Process 4 entered critical section
    Process 4 working in critical section...
    Process 4 completed work in critical section
    Process 4 exited critical section
    All processes completed
    Semaphore removed successfully

============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>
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

void critical_section(int process_id, int semid) {
    printf("Process %d requesting entry to critical section...\n", process_id);
    
    sem_wait(semid);
    
    printf("Process %d entered critical section\n", process_id);
    printf("Process %d working in critical section...\n", process_id);
    sleep(2);
    printf("Process %d completed work in critical section\n", process_id);
    
    sem_signal(semid);
    
    printf("Process %d exited critical section\n", process_id);
}

int main() {
    key_t key;
    int semid;
    union semun arg;
    pid_t pid;
    int num_processes = 4;
    
    key = ftok(".", 65);
    semid = semget(key, 1, 0666 | IPC_CREAT);
    
    if (semid == -1) {
        perror("Semaphore creation failed");
        return 1;
    }
    
    arg.val = 1;
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("Semaphore initialization failed");
        return 1;
    }
    
    printf("Semaphore created with ID: %d\n", semid);
    printf("Creating %d processes to access critical section\n", num_processes);
    
    for (int i = 1; i <= num_processes; i++) {
        pid = fork();
        if (pid == 0) {
            critical_section(i, semid);
            exit(0);
        } else if (pid < 0) {
            perror("Fork failed");
            return 1;
        }
    }
    
    for (int i = 0; i < num_processes; i++) {
        wait(NULL);
    }
    
    printf("All processes completed\n");
    
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("Semaphore removal failed");
        return 1;
    }
    
    printf("Semaphore removed successfully\n");
    
    return 0;
}
