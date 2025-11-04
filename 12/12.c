/*
============================================================================
Name : 12

Author : Pulkit Goyal

Description : Write a program to create an orphan process. Use kill system call to send SIGKILL signal to the parent process from the child process.

Date:25 Sep,2025

Output:
   Parent, PID 43228, Child PID 43229
    Child, Killing parent with PID 43228
    Killed
    pulkit@pulkit-HP-250-G7-Notebook-PC:~/Documents/SS/Ass2/12$ Orphan, new parent PID: 2206
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <stdlib.h>

int main() {
    int pid = fork();
    
    if (pid == 0) {
        sleep(1);
        printf("Child, Killing parent with PID %d\n", getppid());
        kill(getppid(), SIGKILL);
        sleep(1);
        printf("Orphan, new parent PID: %d\n", getppid());
        exit(0);
    } else {
        printf("Parent, PID %d, Child PID %d\n", getpid(), pid);
        sleep(10);
        printf("Parent, Still alive\n");  // this will not print
    }
    
    return 0;
}