/*
============================================================================
Name : 11

Author : Pulkit Goyal

Description : Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal-use sigaction system call.

Date :25 Sep,2025

Output:
    SIGINT ignored. Press Ctrl+C for 5 seconds...
    ^C^C^C^CSIGINT reset to default. Press Ctrl+C to exit...
    ^C
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    struct sigaction sa;
    
    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    
    sigaction(SIGINT, &sa, NULL);
    
    printf("SIGINT ignored. Press Ctrl+C for 5 seconds...\n");
    sleep(5);
    
    sa.sa_handler = SIG_DFL;
    sigaction(SIGINT, &sa, NULL);
    
    printf("SIGINT reset to default. Press Ctrl+C to exit...\n");
    sleep(10);
    
    return 0;
}