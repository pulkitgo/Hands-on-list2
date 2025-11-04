/*
============================================================================
Name : 8d

Author : Pulkit Goyal

Description : Write a separate program using signal system call to catch SIGALRM (use alarm system call)

Date: 24th Sep 2025

Output:
    Still waiting...
    Still waiting...
    Still waiting...
    ^C
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void  func(int sig) 
{
    printf("Caught SIGALRM signal: %d\n", sig);
}

int main() 
{
    signal(SIGALRM, func);

    alarm(3); //alarm of 3 second
    while(1) 
    {
        printf("Still waiting...\n");
        sleep(1);
    }
    return 0;
}
