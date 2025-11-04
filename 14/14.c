/*
============================================================================
Name : 14

Author : Pulkit Goyal

Description :Write a simple program to create a pipe, write to the pipe, read from pipe and display on the monitor.
Date:25 Sep,2025

Output:
   Read from pipe: Hello from pipe!
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];
    int pid;
    char write_msg[] = "Hello from pipe!";
    char read_msg[100];
    
    pipe(pipefd);
    
    pid = fork();
    
    if (pid == 0) {
        close(pipefd[0]);
        write(pipefd[1], write_msg, strlen(write_msg) + 1);
        close(pipefd[1]);
    } else {
        close(pipefd[1]);
        read(pipefd[0], read_msg, sizeof(read_msg));
        printf("Read from pipe: %s\n", read_msg);
        close(pipefd[0]);
        wait(NULL);
    }
    
    return 0;
}