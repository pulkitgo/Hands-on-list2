/*
============================================================================
Name : 30b

Author : Pulkit Goyal

Description : Attach with O_RDONLY and check whether you are able to overwrite.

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
    
    data = (char*) shmat(shmid, NULL, SHM_RDONLY);
    
    printf("Current data: %s\n", data);
    strcpy(data, "Trying to overwrite"); //code run successully but fails
    
    return 0;
}
