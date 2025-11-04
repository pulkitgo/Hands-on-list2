/*
============================================================================
Name : 19c

Author : Pulkit Goyal

Description :Create a FIFO file while using strace command to find out, which command (mknod or mkfifo) is better.

Date:26 Sep,2025

Output:
    pulkit@pulkit-HP-250-G7-Notebook-PC:~/Documents/SS/Ass2/19$ strace -e trace=mknod ./19
    +++ exited with 0 +++
    
============================================================================
*/
#define _GNU_SOURCE
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    char fifo_mknod[] = "fifo_mknod";
    char fifo_mkfifo[] = "fifo_mkfifo";
    
    mknod(fifo_mknod, S_IFIFO | 0666, 0); //mknod
    
    mkfifo(fifo_mkfifo, 0666); //mkfifo
    
    //strace -e trace=mknod ./19c

    return 0;
}