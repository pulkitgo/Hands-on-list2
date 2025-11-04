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
