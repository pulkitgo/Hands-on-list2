/*
============================================================================
Name : 13a

Author : Pulkit Goyal

Description :Write two programs: first program is waiting to catch SIGSTOP signal, the second program will send the signal (using kill system call). Find out whether the first program is able to catch the signal or not.

Date:25 Sep,2025

Output:
   terminal 1 sigaction failed: Invalid argument
        Running with PID-44048
        Running with PID-44048
        Running with PID-44048
        Running with PID-44048
        Running with PID-44048
        Running with PID-44048
        Running with PID-44048
        Running with PID-44048
        ...
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>

void func(int sig) {
    printf("Signal number: %d\n", sig);
}

int main() {
    struct sigaction sa;
    
    sa.sa_handler = func;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    
    if (sigaction(SIGSTOP, &sa, NULL) == -1) {
        perror("sigaction failed");
    } 
    
    while(1) {
        printf("Running with PID-%d\n", getpid());
        sleep(2);
    }
    
    return 0;
}