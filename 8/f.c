/*
============================================================================
Name : 8f

Author : Pulkit Goyal

Description : Write a separate program using signal system call to catch SIGVTALRM (use setitimer system call)

Date: 24th Sep 2025

Output:
    ...
    Program running...
    Program running...
    Program running...
    Program running...
    Caught SIGVTALRM signal: 26
    Program running...
    Program running...
    Program running...
    Program running...
    Caught SIGVTALRM signal: 26
    ...
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void func(int sig) {
    printf("Caught SIGVTALRM signal: %d\n", sig);
}

int main() {
    struct itimerval timer;
    
    signal(SIGVTALRM, func);
    
    timer.it_value.tv_sec = 2;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1;
    timer.it_interval.tv_usec = 0;
    
    setitimer(ITIMER_VIRTUAL, &timer, NULL);
    
    while(1) {
        printf("Program running...\n");
        for(int i = 0; i < 100000000; i++);
    }
    
    return 0;
}
