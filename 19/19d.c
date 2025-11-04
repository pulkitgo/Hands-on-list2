/*
============================================================================
Name : 19d

Author : Pulkit Goyal

Description :Create a FIFO file by mknod system call

Date:26 Sep,2025

Output:
    
============================================================================
*/
#define _GNU_SOURCE
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    char fifo_name[] = "my_fifo_mknod";
    
    mknod(fifo_name, S_IFIFO | 0666, 0);
    
    return 0;
}