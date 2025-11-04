/*
============================================================================
Name : 25d

Author : Pulkit Goyal

Description : Write a program to print a message queue's (use msqid_ds and ipc_perm structures) time of last change in the message queue.

Date:28 Sep,2025

Output:
    Last change time: Wed Oct  1 19:41:40 2025
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>
#include <time.h>

int main() {
    key_t key;
    int msgid;
    struct msqid_ds buf;
    
    key = ftok(".", 65);
    msgid = msgget(key, 0666 | IPC_CREAT);
    
    msgctl(msgid, IPC_STAT, &buf);
    printf("Last change time: %s", ctime(&buf.msg_ctime));
    
    return 0;
}