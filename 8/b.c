/*
============================================================================
Name : 8b

Author : Pulkit Goyal

Description : Write a separate program using signal system call to catch SIGINT

Date: 24th Sep 2025

Output:
	(Press Ctrl+C)
    ^CCaught SIGINT signal: 2
    Ctrl+Z to stop(Press Ctrl+C)
    ^CCaught SIGINT signal: 2
    Ctrl+Z to stop(Press Ctrl+C)
    (Press Ctrl+C)
    (Press Ctrl+C)
    (Press Ctrl+C)
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void func(int sig) {
    printf("Caught SIGINT signal: %d\n", sig);
    printf("Ctrl+Z to stop");
}

int main() {
    signal(SIGINT, func);
    
    while(1) {
        printf("(Press Ctrl+C)\n");
        sleep(2);
    }
    
    return 0;
}
