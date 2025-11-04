/*
============================================================================
Name : 29

Author : Pulkit Goyal

Description : Write a program to remove the message queue.

Date:29 Sep,2025

Output:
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
    msgid = msgget(key, 0666);
    
    msgctl(msgid, IPC_RMID, NULL);
    
    return 0;
}
