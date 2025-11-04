/*
============================================================================
Name : 27

Author : Pulkit Goyal

Description : Write a program to receive messages from the message queue.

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
    0x41061ab0 3          pulkit     666        200          2           
    0x41061a89 4          pulkit     666        0            0           
    0xffffffff 5          pulkit     666        0            0           
    0x41061b1c 6          pulkit     754        400          4    
============================================================================
*/
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <stdlib.h>

struct message {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key;
    int msgid;
    struct message msg;
    
    key = ftok(".", 65);
    msgid = msgget(key, 0666 | IPC_CREAT);
    
    msg.msg_type = 1;
    strcpy(msg.msg_text, "Hello from sender!");
    
    msgsnd(msgid, &msg, sizeof(msg.msg_text), 0);
    printf("Message sent: %s\n", msg.msg_text);
    
    strcpy(msg.msg_text, "Second message");
    msgsnd(msgid, &msg, sizeof(msg.msg_text), 0);
    printf("Message sent: %s\n", msg.msg_text);
    
    return 0;
}
