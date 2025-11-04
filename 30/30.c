/*
============================================================================
Name : 30

Author : Pulkit Goyal

Description : Write a program to create a shared memory.

Date:29 Sep,2025

Output:
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdlib.h>

int main() {
    key_t key;
    int shmid;
    
    key = ftok(".", 65);
    shmid = shmget(key, 1024, 0666 | IPC_CREAT);
    
    printf("Key: %d\n", key);
    printf("Shared memory ID: %d\n", shmid);
    
    return 0;
}
