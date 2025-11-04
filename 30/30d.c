/*
============================================================================
Name : 30d

Author : Pulkit Goyal

Description : remove the shared memory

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
    
    data = (char*) shmat(shmid, NULL, 0);

    strcpy(data, "Data before removal");
    printf("Data written: %s\n", data);
    
    shmdt(data);
    shmctl(shmid, IPC_RMID, NULL); 
    // comment(line 23) run program then run ipcs -m
    // uncomment(line 23) run program then run ipcs -m , space shown removed
    
    return 0;
}