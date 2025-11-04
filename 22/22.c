/*
============================================================================
Name : 22

Author : Pulkit Goyal

Description : Write a program to wait for data to be written into FIFO within 10 seconds, use select system call with FIFO.

Date:27 Sep,2025

Output:
    echo "HELLO">datafifo
            |
            v
    Data received: HELLO
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd;
    fd_set readfds;
    struct timeval timeout;
    char buffer[100];
    int result;
    mkfifo("datafifo", 0666);
    fd = open("datafifo", O_RDONLY | O_NONBLOCK);
    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);
    timeout.tv_sec = 10;
    timeout.tv_usec = 0;
    result = select(fd + 1, &readfds, NULL, NULL, &timeout);
    if (result == -1) {
        perror("select failed");
    } else if (result == 0) {
        printf("Timeout: No data received within 10 seconds\n");
    } else {
        if (FD_ISSET(fd, &readfds)) {
            read(fd, buffer, sizeof(buffer));
            printf("Data received: %s", buffer);
        }
    }
    
    close(fd);
    unlink("datafifo");
    
    return 0;
}
