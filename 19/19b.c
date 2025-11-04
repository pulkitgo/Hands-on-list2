/*
============================================================================
Name : 19b

Author : Pulkit Goyal

Description :Create a FIFO file by mkfifo command

Date:26 Sep,2025

Output:
    
============================================================================
*/
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main() 
{
    char fifo_name[] = "myfifo2";
    mkfifo(fifo_name, 0666);    
    return 0;
}