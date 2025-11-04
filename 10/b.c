/*
============================================================================
Name : 10c

Author : Pulkit Goyal

Description : Write a C program sigaction system call to catch SIGINT
Date 25 Sep,2025

Output:
    ^C
    Caught Signal number: 2
    ^C
    Caught Signal number: 2
    ^C
    Caught Signal number: 2
    ^C
    Caught Signal number: 2
    ^Z
    [1]+  Stopped   
============================================================================
*/
#include <stdio.h>
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

void sigint_handler(int sig) {
    printf("\nCaught Signal number: %d\n", sig);
}

int main() {
    struct sigaction sa;
    
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    
    sigaction(SIGINT, &sa, NULL);
    
    while(1) {
        sleep(1); // ctrl+c wont work (use ctrl+z).
    }
    
    return 0;
}