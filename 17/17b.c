/*
============================================================================
Name : 17b

Author : Pulkit Goyal

Description :Write a program to execute ls -l | wc using dup2

Date:26 Sep,2025

Output:
    5      38     214
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    int pipefd[2];
    pid_t pid1, pid2;
    
    pipe(pipefd);
    
    pid1 = fork();
    
    if (pid1 == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        execlp("ls", "ls", "-l", NULL);
        exit(1);
    }
    
    pid2 = fork();
    
    if (pid2 == 0) {
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        execlp("wc", "wc", NULL);
        exit(1);
    }
    
    close(pipefd[0]);
    close(pipefd[1]);
    
    wait(NULL);
    wait(NULL);
    
    return 0;
}