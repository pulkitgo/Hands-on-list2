/*
============================================================================
Name : 16

Author : Pulkit Goyal

Description :Write a program to send and receive data from parent to child vice versa. Use two way communication.

Date:25 Sep,2025

Output:
    How are you child?
    I am alright, and you?
============================================================================
*/
#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<sys/wait.h>
int main()
{
    int pipefd1[2],pipefd2[2];
    pipe(pipefd1);
    pipe(pipefd2);
    int pid=fork();
    char par[]="How are you child?";
    char child[]="I am alright, and you?";
    char par_mess[100],child_mess[100];
    if(pid==0)
    {
        close(pipefd1[1]);
        read(pipefd1[0],par_mess,sizeof(par_mess));
        printf("%s\n",par_mess);
        fflush(stdout);
        sleep(1);
        close(pipefd2[0]);
        write(pipefd2[1],child,strlen(child)+1);
        close(pipefd2[1]);
    }
    else
    {
        close(pipefd1[0]);
        write(pipefd1[1],par,strlen(par)+1);
        close(pipefd1[1]);
        wait(NULL);
        close(pipefd2[1]);
        read(pipefd2[0],child_mess,sizeof(child));
        printf("%s\n",child_mess);
        close(pipefd2[0]);
        sleep(1);
    }
}