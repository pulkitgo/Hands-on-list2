/*
============================================================================
Name : 25f

Author : Pulkit Goyal

Description : Write a program to print a message queue's (use msqid_ds and ipc_perm structures) number of messages in the queue.

Date:28 Sep,2025

Output:
    # message in queue: 0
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
    printf("# message in queue: %lu\n", buf.msg_qnum);
    
    return 0;
}
