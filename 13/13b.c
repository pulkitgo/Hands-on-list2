/*
============================================================================
Name : 13a

Author : Pulkit Goyal

Description :Write two programs: first program is waiting to catch SIGSTOP signal, the second program will send the signal (using kill system call). Find out whether the first program is able to catch the signal or not.

Date:25 Sep,2025

Output:
    terminal 2:
        Input PID-44048
        SIGSTOP sent successfully
============================================================================
*/
#include<stdio.h> 
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main() {
    pid_t target_pid;
    printf("Input PID-");
    scanf("%d", &target_pid); // pass pid taken by 13a.c
    
    if (kill(target_pid, SIGSTOP) == 0) {
        printf("SIGSTOP sent successfully\n");
    } else {
        perror("kill failed");
        return 1;
    }
    
    return 0;
}