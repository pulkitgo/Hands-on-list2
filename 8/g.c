/*
============================================================================
Name : 8g

Author : Pulkit Goyal

Description : Write a separate program using signal system call to catch SIGPROF (use setitimer system call)
Date: 24th Sep 2025

Output:
    ...
    Program running...
    Program running...
    Program running...
    Caught SIGPROF signal: 27
    Program running...
    Program running...
    Program running...
    Caught SIGPROF signal: 27
    Program running...
    ...
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void func(int sig) {
    printf("Caught SIGPROF signal: %d\n", sig);
}

int main() {
    struct itimerval timer;
    
    signal(SIGPROF, func);
    
    timer.it_value.tv_sec = 2;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1;
    timer.it_interval.tv_usec = 0;
    
    setitimer(ITIMER_PROF, &timer, NULL);    
    while(1) {
        printf("Program running...\n");
        for(int i = 0; i < 100000000; i++);
        sleep(1);
    }
    
    return 0;
}
