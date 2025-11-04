/*
============================================================================
Name : 30

Author : Pulkit Goyal

Description : Show data.

Date:29 Sep,2025

Output:
    Key: 1090919321
    Shared memory ID: 22
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdlib.h>

int main() {
    key_t key;
    int shmid;
    char *data;
    
    key = ftok(".", 65);
    shmid = shmget(key, 1024, 0666);
    
    data = (char*) shmat(shmid, NULL, 0);
    
    printf("Data from shared memory: %s\n", data);
    
    shmdt(data);
    
    return 0;
}