/*
============================================================================
Name : 21a

Author : Pulkit Goyal

Description : Write two programs so that both can communicate by FIFO -Use two way communications.

Date:27 Sep,2025

Output:
    //wait will writer write and display what written in writter terminal and viceversa

============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd1, fd2;
    char send_msg[100], recv_msg[100];
    mkfifo("fifo1", 0666);
    mkfifo("fifo2", 0666);
    fgets(send_msg, 100, stdin);
    
    fd1 = open("fifo1", O_WRONLY);
    write(fd1, send_msg, strlen(send_msg) + 1);
    close(fd1);
    
    fd2 = open("fifo2", O_RDONLY);
    read(fd2, recv_msg, 100);
    printf("Program A received: %s", recv_msg);
    close(fd2);
    
    return 0;
}
