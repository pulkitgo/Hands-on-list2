/*
============================================================================
Name : 19e

Author : Pulkit Goyal

Description :Create a FIFO file by mkfifo library function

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
    char fifo_name[] = "my_fifo_mkfifo";
    mkfifo(fifo_name, 0666);
    return 0;
}