/*
============================================================================
Name : 17a

Author : Pulkit Goyal

Description :Write a program to execute ls -l | wc using dup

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
    int pid1, pid2;
    
    pipe(pipefd);
    
    pid1 = fork();
    
    if (pid1 == 0) {
        close(pipefd[0]);
        close(STDOUT_FILENO); // so we can get STDOUT_FILENO as FD when dup called(this happens by default in dup2.)
        dup(pipefd[1]);
        close(pipefd[1]);
        execlp("ls", "ls", "-l", NULL);
        exit(1);
    }
    
    pid2 = fork();
    
    if (pid2 == 0) {
        close(pipefd[1]);
        close(STDIN_FILENO);
        dup(pipefd[0]);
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