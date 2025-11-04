/*
============================================================================
Name : 3

Author : Pulkit Goyal

Description : Write a C program to set (any one) system resource limit. Use setrlimit system call.

Date: 24th Sep 2025

Output:
        Hard limit are same but soft limit changed from 1048576 to 512.
============================================================================
*/
#include<stdio.h>
#include<sys/resource.h>

int main()
{
	struct rlimit prev,new;
	if(getrlimit(RLIMIT_NOFILE,&prev)<0)
		return 1;
	long int cur=prev.rlim_cur;
	new.rlim_cur=512;
	new.rlim_max=prev.rlim_max;
	if(setrlimit(RLIMIT_NOFILE,&new)<0)
		return 1;
	if(getrlimit(RLIMIT_NOFILE,&new)<0)
		return 1;
	printf("Hard limit are same but soft limit changed from %ld to %ld.\n",cur,new.rlim_cur);
	return 0;
}
