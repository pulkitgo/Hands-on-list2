/*
============================================================================
Name : 4

Author : Pulkit Goyal

Description : Write a C program to measure how much time is taken to execute 100 getppid ( )
system call. Use time stamp counter.

Date: 24th Sep 2025

Output:
        Total CPU cycles for 100 getppid() calls with 29774(parent pid)is : 94655
============================================================================
*/
#include<stdio.h>
#include<unistd.h>
#include<stdint.h>
#include<sys/types.h>
long int rdtsc()
{
	long int des;
	__asm__ __volatile__("rdtsc":"=A"(des));
	return des;
}	
int main()
{
	long int s,e;
	int pid;
	s=rdtsc();
	for(int i=0;i<100;i++)
	{
		pid=getppid();
	}
	e=rdtsc();
	printf("Total CPU cycles for 100 getppid() calls with %d(parent pid)is : %ld\n",pid,e-s);
	return 0;
}
	
