/*
============================================================================
Name : 15

Author : Pulkit Goyal

Description :Write a simple program to send some data from parent to the child process.

Date:25 Sep,2025

Output:
   Parent's message
============================================================================
*/
#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<sys/wait.h>
int main()
{
    int pipefd[2];
    int pid;
    pipe(pipefd);
    char par[]="Parent's message\n";
    char child[100];
    pid=fork();
    if(pid==0)
    {
        close(pipefd[1]);
        read(pipefd[0],child,sizeof(child));
        printf("%s",child);
        close(pipefd[0]);
    }
    else
    {
        close(pipefd[0]);
        write(pipefd[1],par,strlen(par)+1);
        close(pipefd[1]);
        wait(NULL);
    }
}