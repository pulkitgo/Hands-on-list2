/*
============================================================================
Name : 23

Author : Pulkit Goyal

Description : Write a program to print the maximum number of files can be opened within a process and size of a pipe (circular buffer).

Date:27 Sep,2025

Output:
    Maximum files per process: 1048576
    Pipe buffer size: 4096 bytes

============================================================================
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/resource.h>

int main() {
    long max_files;
    long pipe_size;
    int pipefd[2];
    
    max_files = sysconf(_SC_OPEN_MAX);
    printf("Maximum files per process: %ld\n", max_files);
    
    pipe(pipefd);
    pipe_size = fpathconf(pipefd[0], _PC_PIPE_BUF);
    printf("Pipe buffer size: %ld bytes\n", pipe_size);
    
    close(pipefd[0]);
    close(pipefd[1]);
    
    return 0;
}
