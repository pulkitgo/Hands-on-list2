/*
============================================================================
Name : 19a

Author : Pulkit Goyal

Description :Create a FIFO file by mknod command

Date:26 Sep,2025

Output:
    
============================================================================
*/
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
int main() {
    char fifo_name[] = "myfifo";
    
    mkfifo(fifo_name, 0666); // to run open 2 temrinals and in T1: echo 'hello' > myfifo  T2:cat myfifo 
    
    return 0;
}