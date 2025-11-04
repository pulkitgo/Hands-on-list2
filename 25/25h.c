/*
============================================================================
Name : 25h

Author : Pulkit Goyal

Description : Write a program to print a message queue's (use msqid_ds and ipc_perm structures) pid of the msgsnd and msgrcv.

Date:28 Sep,2025

Output:
    Message send PID: 0
    Message recieve PID: 0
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
    
    printf("Message send PID: %d\n", buf.msg_lspid);
    printf("Message recieve PID: %d\n",buf.msg_lrpid);
    
    return 0;
}
