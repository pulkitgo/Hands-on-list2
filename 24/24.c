/*
============================================================================
Name : 24

Author : Pulkit Goyal

Description :Write a program to create a message queue and print the key and message queue id.

Date:28 Sep,2025

Output:
    Key: 1090918348
    Message Queue ID: 0

============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>

int main() {
    key_t key;
    int msgid;
    
    key = ftok(".", 65);
    msgid = msgget(key, 0666 | IPC_CREAT);
    
    printf("Key: %d\n", key);
    printf("Message Queue ID: %d\n", msgid);
    
    return 0;
}
