/*
============================================================================
Name : 21b

Author : Pulkit Goyal

Description : Write two programs so that both can communicate by FIFO -Use two way communications.

Date:27 Sep,2025

Output:
    //wait will writer write and display what written in reader terminal and viceversa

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
    
    fd1 = open("fifo1", O_RDONLY);
    read(fd1, recv_msg, 100);
    printf("Program B received: %s", recv_msg);
    close(fd1);
    
    printf("Program B - Enter reply message: ");
    fgets(send_msg, 100, stdin);
    
    fd2 = open("fifo2", O_WRONLY);
    write(fd2, send_msg, strlen(send_msg) + 1);
    close(fd2);
    
    unlink("fifo1");
    unlink("fifo2");
    
    return 0;
}