/*
============================================================================
Name : 28

Author : Pulkit Goyal

Description : Write a program to change the exiting message queue permission. (use msqid_ds structure)

Date:29 Sep,2025

Output:
    Message received: Hello from sender!
    Message received: Second message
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
    printf("Current permissions: %o\n", buf.msg_perm.mode);
    
    buf.msg_perm.mode = 0666;
    
    if (msgctl(msgid, IPC_SET, &buf) == -1) {
        perror("Permission change failed");
        return 1;
    }
    
    msgctl(msgid, IPC_STAT, &buf);
    printf("New permissions: %o\n", buf.msg_perm.mode);
    
    return 0;
}
