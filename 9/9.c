/*
============================================================================
Name : 9

Author : Pulkit Goyal

Description : Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal - Use signal system call.
Date: 24th Sep 2025

Output:
    **Ignoring SIGINT 1/10
    **Ignoring SIGINT 2/10
    **Ignoring SIGINT 3/10
    **^CIgnoring SIGINT 4/10
    **Ignoring SIGINT 5/10
    **Ignoring SIGINT 6/10
    **^CIgnoring SIGINT 7/10
    **Ignoring SIGINT 8/10
    **Ignoring SIGINT 9/10
    **Ignoring SIGINT 10/10
    **Default SIGINT action restored... Press Ctrl+C to exit
    **Default SIGINT action restored... Press Ctrl+C to exit
    **^C

============================================================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    
    signal(SIGINT, SIG_IGN); //Inbuilt function SIG_IGN to ignore
    
    for(int i = 0; i < 10; i++) {
        printf("Ignoring SIGINT %d/10\n", i+1);
        sleep(1);
    }
    
    signal(SIGINT, SIG_DFL); // Default action restored
    
    while(1) {
        printf("Default SIGINT action restored... Press Ctrl+C to exit\n");
        sleep(1);
    }
    
    return 0;
}
