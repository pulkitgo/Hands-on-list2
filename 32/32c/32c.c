/*
============================================================================
Name : 32c

Author : Pulkit Goyal

Description : Write a program to implement semaphore to protect any critical section. protect multiple pseudo resources ( may be two) using counting semaphore
Date:30 Sep,2025

Output: 
    Counting semaphore created with 2 resources
    Creating 5 processes to compete for resources
    Initial available resources: 2

    Process 1 requesting resource...
    Available resources before request: 2
    Process 1 acquired resource! Resources left: 1
    Process 1 using resource (working for 3 seconds)...
    Process 2 requesting resource...
    Available resources before request: 1
    Process 2 acquired resource! Resources left: 0
    Process 2 using resource (working for 3 seconds)...
    Process 5 requesting resource...
    Available resources before request: 0
    Process 3 requesting resource...
    Available resources before request: 0
    Process 4 requesting resource...
    Available resources before request: 0
    Process 1 finished using resource
    Process 1 released resource. Available resources: 0
    Process 5 acquired resource! Resources left: 0
    Process 5 using resource (working for 3 seconds)...
    Process 2 finished using resource
    Process 2 released resource. Available resources: 0
    Process 3 acquired resource! Resources left: 0
    Process 3 using resource (working for 3 seconds)...
    Process 5 finished using resource
    Process 5 released resource. Available resources: 0
    Process 4 acquired resource! Resources left: 0
    Process 4 using resource (working for 3 seconds)...
    Process 3 finished using resource
    Process 3 released resource. Available resources: 1
    Process 4 finished using resource
    Process 4 released resource. Available resources: 2

    All processes completed
    Final available resources: 2
    Semaphore removed
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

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

int get_semaphore_value(int semid) {
    return semctl(semid, 0, GETVAL);
}

void use_resource(int semid, int process_id) {
    printf("Process %d requesting resource...\n", process_id);
    printf("Available resources before request: %d\n", get_semaphore_value(semid));
    
    sem_wait(semid);
    
    printf("Process %d acquired resource! Resources left: %d\n", process_id, get_semaphore_value(semid));
    printf("Process %d using resource (working for 3 seconds)...\n", process_id);
    sleep(3);
    
    printf("Process %d finished using resource\n", process_id);
    sem_signal(semid);
    
    printf("Process %d released resource. Available resources: %d\n", process_id, get_semaphore_value(semid));
}

int main() {
    key_t key;
    int semid;
    union semun arg;
    pid_t pid;
    int num_resources = 2;
    int num_processes = 5;
    
    key = ftok(".", 65);
    semid = semget(key, 1, 0666 | IPC_CREAT);
    
    arg.val = num_resources;
    semctl(semid, 0, SETVAL, arg);
    
    printf("Counting semaphore created with %d resources\n", num_resources);
    printf("Creating %d processes to compete for resources\n", num_processes);
    printf("Initial available resources: %d\n\n", get_semaphore_value(semid));
    
    for (int i = 1; i <= num_processes; i++) {
        pid = fork();
        if (pid == 0) {
            srand(time(NULL) + getpid());
            sleep(rand() % 3);
            use_resource(semid, i);
            exit(0);
        }
    }
    
    for (int i = 0; i < num_processes; i++) {
        wait(NULL);
    }
    
    printf("\nAll processes completed\n");
    printf("Final available resources: %d\n", get_semaphore_value(semid));
    
    semctl(semid, 0, IPC_RMID);
    printf("Semaphore removed\n");
    
    return 0;
}
