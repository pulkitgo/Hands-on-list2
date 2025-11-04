/*
============================================================================
Name : 1.c

Author : Pulkit Goyal

Description : Write a C program to set a interval timer in 10sec and 10micro second ITIMER_PROF

Date: 24th Sep 2025

Output:
	1
	2
	3
	4
	5
	6
	7
	8
	9
============================================================================
*/
#include<stdio.h>
#include<signal.h>
#include<sys/time.h>
#include<unistd.h>
#include<string.h>
#include<stdlib.h>
int i=0;
void func(int sig)
{
	i++;
	if(i==10)exit(0);
	//for(int j=1;j<=i;j++)
	printf("%d",i);
	printf("\n");
}
int main()
{
	struct sigaction sigma;
	struct itimerval timer;
	memset(&sigma,0,sizeof(sigma));
	sigma.sa_handler=func;
	sigemptyset(&sigma.sa_mask);
	sigaction(SIGPROF,&sigma,NULL);
	timer.it_value.tv_sec=10;
	timer.it_value.tv_usec=10;
	timer.it_interval.tv_sec=1;
	timer.it_interval.tv_usec=0;
	setitimer(ITIMER_PROF,&timer,NULL);
	while(1)
	{
		int j=0;
		for(int k=0;k<50000000;k++) //CPU
		{
			j=1;
		}

		sleep(1); //system time
		//prof count both system and cpu time 
	}
	return 0;
}
