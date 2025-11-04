/*
============================================================================
Name : 25g

Author : Pulkit Goyal

Description : Write a program to print a message queue's (use msqid_ds and ipc_perm structures) maximum number of bytes allowed.

Date:28 Sep,2025

Output:
    Maximum bytes allowed in message queue: 16384
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>

int main() {
    key_t key;
    int msgid;
    struct msqid_ds buf;
    
    key = ftok(".", 65);
    msgid = msgget(key, 0666 | IPC_CREAT);
    
    msgctl(msgid, IPC_STAT, &buf);
    
    printf("Maximum bytes allowed in message queue: %lu\n", buf.msg_qbytes);
    
    return 0;
}
