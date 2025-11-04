/*
============================================================================
Name : 8e

Author : Pulkit Goyal

Description : Write a separate program using signal system call to catch SIGALRM (use setitimer system call)

Date: 24th Sep 2025

Output:
    Caught SIGALRM signal: 14
    Caught SIGALRM signal: 14
    Caught SIGALRM signal: 14
    Caught SIGALRM signal: 14...
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void func(int sig) {
    printf("Caught SIGALRM signal: %d\n", sig);
}

int main() {
    struct itimerval timer;
    
    signal(SIGALRM, func);
    
    timer.it_value.tv_sec = 3; //first after 3 sec
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 2; // then every 2 sec
    timer.it_interval.tv_usec = 0;
    
    setitimer(ITIMER_REAL, &timer, NULL);
    
    while(1) 
    {
        sleep(1);
    }
    
    return 0;
}
