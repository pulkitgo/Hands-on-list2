/*
============================================================================
Name : 10c

Author : Pulkit Goyal

Description : Write a C program sigaction system call to catch SIGFPE

Date 25 Sep,2025

Output:
    aught Signal number: 8
    Caught Signal number: 8
    Caught Signal number: 8
    Caught Signal number: 8
    Caught Signal number: 8
    .
    .
    .....
============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void func(int sig) {
    printf("Caught Signal number: %d\n", sig);
    sleep(1);
}

int main() {
    struct sigaction sa;
    
    sa.sa_handler = func;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    
    sigaction(SIGFPE, &sa, NULL);
    
    int x = 10;
    int y = 0;
    int result = x / y;
    
    printf("Result: %d\n", result);
    
    return 0;
}