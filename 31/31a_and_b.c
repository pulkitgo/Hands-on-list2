/*
============================================================================
Name : 31 a,b

Author : Pulkit Goyal

Description : Write a program to create a both semaphore and initialize value to the semaphore.

Date:29 Sep,2025

Output:
    Semaphore 0 initialized to value: 5
    Binary semaphore 1 initialized to value: 1
    Current semaphore 0(Counting) value: 5
    Current semaphore 1(Binary) value: 
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <stdlib.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int main() {
    key_t key;
    int semid;
    union semun arg;
    
    key = ftok(".", 65);
    
    semid = semget(key, 2, 0666 | IPC_CREAT);
    // Counting ID=0 , Binary ID=1

    arg.val = 5; //initilizing max value 
    semctl(semid, 0, SETVAL, arg);
    printf("Semaphore 0 initialized to value: %d\n", arg.val);
    
    arg.val = 1;//initializing max value
    semctl(semid, 1, SETVAL, arg);
    printf("Binary semaphore 1 initialized to value: %d\n", arg.val);
    
    printf("Current semaphore 0(Counting) value: %d\n", semctl(semid, 0, GETVAL));
    printf("Current semaphore 1(Binary) value: %d\n", semctl(semid, 1, GETVAL));
    
    return 0;
}
