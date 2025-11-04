/*
============================================================================
Name : 10a

Author : Pulkit Goyal

Description : Write a C program sigaction system call to catch SIGSEGV
Date 25 Sep,2025
Output:Caught SIGSEGV signal: 11
============================================================================
*/
#include <stdio.h>
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

void func(int sig) {
    printf("Caught SIGSEGV signal: %d\n", sig);
    exit(1);
}

int main() {
    struct sigaction sa;
    
    sa.sa_handler = func;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    
    sigaction(SIGSEGV, &sa, NULL); // make ready to call handler(func)
    
    int *p = NULL;
    *p = 42;
    
    printf("segment fault makes flow not reachable till here.\n");
    return 0;
}
