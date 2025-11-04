/*
============================================================================
Name : 5

Author : Pulkit Goyal

Description : Write a C program to print the system limitations.

Date: 24th Sep 2025

Output:
        Maximum length of arguments to exec family: 2097152 bytes
        Maximum number of simultaneous processes per user: 30297
        Number of clock ticks per second: 100
        Maximum number of open files: 1024
        Size of a page: 4096 bytes
        Total number of pages in physical memory: 1977855
        Number of currently available pages: 497228
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <sys/resource.h>
#include <sys/sysinfo.h>

int main() {
    long value;
    struct rlimit rl;
    struct sysinfo si;
    
    value = sysconf(_SC_ARG_MAX);
    printf("Maximum length of arguments to exec family: %ld bytes\n", value);
    
    value = sysconf(_SC_CHILD_MAX);
    printf("Maximum number of simultaneous processes per user: %ld\n", value);
    
    value = sysconf(_SC_CLK_TCK);
    printf("Number of clock ticks per second: %ld\n", value);
    
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0) {
        printf("Maximum number of open files: %lu\n", rl.rlim_cur);
    }
    
    value = sysconf(_SC_PAGESIZE);
    printf("Size of a page: %ld bytes\n", value);
    
    value = sysconf(_SC_PHYS_PAGES);
    printf("Total number of pages in physical memory: %ld\n", value);
    
    value = sysconf(_SC_AVPHYS_PAGES);
    printf("Number of currently available pages: %ld\n", value);
    
    return 0;
}
