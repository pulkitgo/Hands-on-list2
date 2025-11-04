/*
============================================================================
Name : 30a

Author : Pulkit Goyal

Description : Write some data to the shared memory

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
    
    data = (char*) shmat(shmid, NULL, 0);
    
    strcpy(data, "A. Write some data in shared memory!");
    
    return 0;
}
