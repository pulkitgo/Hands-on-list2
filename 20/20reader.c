/*
============================================================================
Name : 20reader

Author : Pulkit Goyal

Description : Write two programs so that both can communicate by FIFO -Use one way communication.

Date:27 Sep,2025

Output:
    //wait will writer write and display what written in writter terminal

============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    int fd;
    char msg[100];
    mkfifo("myfifo", 0666);
    fd = open("myfifo", O_RDONLY);
    read(fd, msg, 100);
    close(fd);
    unlink("myfifo");
    printf("%s",msg);
    return 0;
}