/*
============================================================================
Name : 27a

Author : Pulkit Goyal

Description : Write a program to receive messages from the message queue, with 0 as a flag.

Date:28 Sep,2025

Output:
    Message sent: Hello from sender!
    Message sent: Second message
    
    ipcs-q
        ------ Message Queues --------
    key        msqid      owner      perms      used-bytes   messages    
    0x410617cc 0          pulkit     666        0            0           
    0x41061824 1          pulkit     666        0            0           
    0x41061965 2          pulkit     644        400          4           
    0x41061ab0 3          pulkit     666        200->0       2->0           
    0x41061a89 4          pulkit     666        0            0           
    0xffffffff 5          pulkit     666        0            0           
    0x41061b1c 6          pulkit     754        400          4    
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>

struct message {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key;
    int msgid;
    struct message msg;
    
    key = ftok(".", 65); //RUN 27.c FIRST !!!
    msgid = msgget(key, 0666 | IPC_CREAT);
    
    msgrcv(msgid, &msg, sizeof(msg.msg_text), 1, 0);
    printf("Message received: %s\n", msg.msg_text);
    
    msgrcv(msgid, &msg, sizeof(msg.msg_text), 1, 0);
    printf("Message received: %s\n", msg.msg_text);
    
    return 0;
}


// Running 27.c add message in queue, run 27a prints and remove message. On empty 27a will wait due to 0 as flag.