/*
============================================================================
Name : 32b

Author : Pulkit Goyal

Description : Write a program to implement semaphore to protect any critical section. protect shared memory from concurrent write access
Date:30 Sep,2025

Output: 
    Shared memory and semaphore created
    Initial counter: 0
    Process 1 acquiring lock for write...
    Process 1 in critical section - writing
    Process 2 acquiring lock for write...
    Process 3 acquiring lock for write...
    Process 1 wrote: Updated by process 1, count: 1
    Process 1 released lock
    Process 2 in critical section - writing
    Process 2 wrote: Updated by process 2, count: 2
    Process 1 acquiring lock for write...
    Process 2 released lock
    Process 3 in critical section - writing
    Process 2 acquiring lock for write...
    Process 3 wrote: Updated by process 3, count: 3
    Process 3 released lock
    Process 1 in critical section - writing
    Process 3 acquiring lock for write...
    Process 1 wrote: Updated by process 1, count: 4
    Process 1 released lock
    Process 2 in critical section - writing
    Process 1 acquiring lock for write...
    Process 2 wrote: Updated by process 2, count: 5
    Process 2 released lock
    Process 3 in critical section - writing
    Process 2 acquiring lock for write...
    Process 3 wrote: Updated by process 3, count: 6
    Process 3 released lock
    Process 1 in critical section - writing
    Process 3 acquiring lock for write...
    Process 1 wrote: Updated by process 1, count: 7
    Process 1 released lock
    Process 2 in critical section - writing
    Process 2 wrote: Updated by process 2, count: 8
    Process 2 released lock
    Process 3 in critical section - writing
    Process 3 wrote: Updated by process 3, count: 9
    Process 3 released lock

    Final results:
    Counter: 9
    Message: Updated by process 3, count: 9
    Shared memory and semaphore removed
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>
#include <sys/wait.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

struct shared_data {
    int counter;
    char message[100];
};

void sem_wait(int semid) {
    struct sembuf sb = {0, -1, 0};
    semop(semid, &sb, 1);
}

void sem_signal(int semid) {
    struct sembuf sb = {0, 1, 0};
    semop(semid, &sb, 1);
}

void writer_process(int shmid, int semid, int proc_id) {
    struct shared_data *data;
    
    data = (struct shared_data*) shmat(shmid, NULL, 0);
    
    for (int i = 0; i < 3; i++) {
        printf("Process %d acquiring lock for write...\n", proc_id);
        sem_wait(semid);
        
        printf("Process %d in critical section - writing\n", proc_id);
        data->counter++;
        sprintf(data->message, "Updated by process %d, count: %d", proc_id, data->counter);
        sleep(1);
        printf("Process %d wrote: %s\n", proc_id, data->message);
        
        sem_signal(semid);
        printf("Process %d released lock\n", proc_id);
        sleep(1);
    }
    
    shmdt(data);
}

int main() {
    key_t key;
    int shmid, semid;
    union semun arg;
    struct shared_data *data;
    pid_t pid;
    
    key = ftok(".", 65);
    
    shmid = shmget(key, sizeof(struct shared_data), 0666 | IPC_CREAT);
    semid = semget(key, 1, 0666 | IPC_CREAT);
    
    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);
    
    data = (struct shared_data*) shmat(shmid, NULL, 0);
    data->counter = 0;
    strcpy(data->message, "Initial message");
    shmdt(data);
    
    printf("Shared memory and semaphore created\n");
    printf("Initial counter: 0\n");
    
    for (int i = 1; i <= 3; i++) {
        pid = fork();
        if (pid == 0) {
            writer_process(shmid, semid, i);
            exit(0);
        }
    }
    
    for (int i = 0; i < 3; i++) {
        wait(NULL);
    }
    
    data = (struct shared_data*) shmat(shmid, NULL, 0);
    printf("\nFinal results:\n");
    printf("Counter: %d\n", data->counter);
    printf("Message: %s\n", data->message);
    shmdt(data);
    
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID);
    
    printf("Shared memory and semaphore removed\n");
    
    return 0;
}
