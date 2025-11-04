/*
============================================================================
Name : 20writer

Author : Pulkit Goyal

Description : Write two programs so that both can communicate by FIFO -Use one way communication.

Date:27 Sep,2025

Output:
    //write here will display after pressing enter
    
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd;
    char msg[100];
    mkfifo("myfifo", 0666);
    fd = open("myfifo", O_WRONLY);
    fgets(msg, 100, stdin);
    write(fd, msg, strlen(msg) + 1);
    close(fd);
    
    return 0;
}
