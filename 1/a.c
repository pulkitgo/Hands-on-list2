/*
============================================================================
Name : 1.a

Author : Pulkit Goyal

Description : Write a C program to set a interval timer in 10sec and 10micro second ITIMER_REAL

Date: 24th Sep 2025

Output:
	1
	2
	3
	4
	5
	6
============================================================================
*/
#include<stdio.h>
#define _GNU_SOURCE
#include<signal.h>
#include<sys/time.h>
#include<stdlib.h>
#include<string.h>
int i=0;
void func(int sig)
{
	printf("%d\n",++i);
	if(i>5)exit(0);
}
int main()
{
	struct itimerval timer;
	struct sigaction sigma;

	memset(&sigma,0,sizeof(sigma));
	sigma.sa_handler=func;
	sigemptyset(&sigma.sa_mask);
	sigaction(SIGALRM,&sigma,NULL);
	timer.it_value.tv_sec=10;
	timer.it_value.tv_usec=10;
	timer.it_interval.tv_sec=1;
	timer.it_interval.tv_usec=0;
	//interval of 1 sec after 10000010 microsecs
	setitimer(ITIMER_REAL,&timer,NULL);
	while(1)
	{
		sleep(1);
	}
	return 0;
}
