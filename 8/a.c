/*
============================================================================
Name : 8a

Author : Pulkit Goyal

Description : Write a separate program using signal system call to catch SIGSEGV

Date: 24th Sep 2025

Output:
	NOT VALID-11
============================================================================
*/
#include<stdio.h>
#include<signal.h>
#include<unistd.h>
#include<stdlib.h>

void func(int sig)
{
	printf("NOT VALID-%d\n",sig);
	exit(1);
}

int main()
{
	int* n=NULL;
	signal(SIGSEGV,func);
	*n=42;
	return 0;
}
