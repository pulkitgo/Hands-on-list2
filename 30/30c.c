/*
============================================================================
Name : 30c

Author : Pulkit Goyal

Description : detach the shared memory

Date:29 Sep,2025

Output:
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <stdlib.h>

int main() {
    key_t key;
    int shmid;
    char *data;
    
    key = ftok(".", 65);
    shmid = shmget(key, 1024, 0666 | IPC_CREAT);
    printf("Shared memory created with ID: %d\n", shmid);
    
    data = (char*) shmat(shmid, NULL, 0); // deatach != delete data

    printf("Shared memory attached at address: %p\n", data);
    
    strcpy(data, "Hello World!");
    printf("Data written: %s\n", data);
    
    shmdt(data);
    
    return 0;
}
