/*
============================================================================
Name : 25c

Author : Pulkit Goyal

Description : Write a program to print a message queue's (use msqid_ds and ipc_perm structures) time of last message sent and received.

Date:28 Sep,2025

Output:
    Last message sent time: Thu Jan  1 05:30:00 1970
    Last message received time: Thu Jan  1 05:30:00 1970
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
    printf("Last message sent time: %s", ctime(&buf.msg_stime));
    printf("Last message received time: %s", ctime(&buf.msg_rtime));
    
    return 0;
}