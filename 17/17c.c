/*
============================================================================
Name : 17c

Author : Pulkit Goyal

Description :Write a program to execute ls -l | wc using fcntl

Date:26 Sep,2025

Output:
    5      38     214
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>

int main() {
    int pipefd[2];
    pid_t pid1, pid2;
    
    pipe(pipefd);
    
    pid1 = fork();
    
    if (pid1 == 0) {
        close(pipefd[0]);
        close(STDOUT_FILENO); //it is required as it works as dup+(choosen starting point)
        fcntl(pipefd[1], F_DUPFD, STDOUT_FILENO);
        close(pipefd[1]);
        execlp("ls", "ls", "-l", NULL);
        exit(1);
    }
    
    pid2 = fork();
    
    if (pid2 == 0) {
        close(pipefd[1]);
        close(STDIN_FILENO);
        fcntl(pipefd[0], F_DUPFD, STDIN_FILENO);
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