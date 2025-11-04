/*
============================================================================
Name : 18

Author : Pulkit Goyal

Description :Write a program to find out total number of directories on the pwd. execute ls -l | grep ^d | wc ? Use only dup2.

Date:26 Sep,2025

Output:
    0       0       0
============================================================================
*/
#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
#include<stdlib.h>

int main()
{
    int pipefd1[2], pipefd2[2];
    int pid1, pid2, pid3;
    
    pipe(pipefd1);
    pipe(pipefd2);
    
    pid1 = fork();
    if(pid1 == 0)
    {
        close(pipefd1[0]);
        close(pipefd2[0]);
        close(pipefd2[1]);
        dup2(pipefd1[1], STDOUT_FILENO);
        close(pipefd1[1]);
        execlp("ls", "ls", "-l", NULL);
        exit(1);
    }
    
    pid2 = fork();
    if(pid2 == 0)
    {
        close(pipefd1[1]);
        close(pipefd2[0]);
        dup2(pipefd1[0], STDIN_FILENO);
        dup2(pipefd2[1], STDOUT_FILENO);
        close(pipefd1[0]);
        close(pipefd2[1]);
        execlp("grep", "grep", "^d", NULL);
        exit(1);
    }
    
    pid3 = fork();
    if(pid3 == 0)
    {
        close(pipefd1[0]);
        close(pipefd1[1]);
        close(pipefd2[1]);
        dup2(pipefd2[0], STDIN_FILENO);
        close(pipefd2[0]);
        execlp("wc", "wc", NULL);
        exit(1);
    }
    
    close(pipefd1[0]);
    close(pipefd1[1]);
    close(pipefd2[0]);
    close(pipefd2[1]);
    
    wait(NULL);
    wait(NULL);
    wait(NULL);
    
    return 0;
}