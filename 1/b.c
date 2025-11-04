/*
============================================================================
Name : 1.b

Author : Pulkit Goyal

Description : Write a C program to set a interval timer in 10sec and 10micro second ITIMER_VIRTUAL

Date: 24th Sep 2025

Output:
	*
	**
	***
	****
	*****
	******
	*******
	********
	*********
============================================================================
*/
#include<stdio.h>
#include<signal.h>
#include<unistd.h>
#include<sys/time.h>
#include<string.h>
#include<stdlib.h>
int i=0;
int func(int sig)
{
	i++;
	if(i==10)exit(0);
	for(int j=1;j<=i;j++)
		printf("*");
	printf("\n");
}
int main()
{
	struct sigaction sigma;
	struct itimerval timer;
	memset(&sigma,0,sizeof(sigma));
	sigma.sa_handler=func;
	sigemptyset(&sigma.sa_mask);
	sigaction(SIGVTALRM,&sigma,NULL);
	timer.it_value.tv_sec=10;
	timer.it_value.tv_usec=10;
	timer.it_interval.tv_sec=1;
	timer.it_interval.tv_usec=0;
	setitimer(ITIMER_VIRTUAL,&timer,NULL);
	while(1)
	{
		for(int i=0;i<100000000;i++)
		{
			//take approx 1 sec
		}
	}
}
