/*
============================================================================
Name : 8c

Author : Pulkit Goyal

Description : Write a separate program using signal system call to catch SIGFPE

Date: 24th Sep 2025

Output:
	caught SIGFPE (Floating Point Exception) signal: 8
============================================================================
*/
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

void func(int sig) {
    printf("Caught SIGFPE (Floating Point Exception) signal: %d\n", sig);
    exit(1);
}

int main() {
    signal(SIGFPE, func);    
    int a = 1;
    int b = 0;
    int result = a / b;
    
    printf("Result: %d\n", result);
    return 0;
}
