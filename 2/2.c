/*
============================================================================
Name : 2

Author : Pulkit Goyal

Description : Write a C program to print the system resource limits. Use getrlimit system call.

Date: 24th Sep 2025

Output:
        CPU TIME :Infinite/INFINITE
        FILE SIZE :Infinite/INFINITE
        NUMBER OF PROCESS :30297/30297
        DATA(in bytes) :Infinite/INFINITE
        STACK SIZE :8388608/INFINITE
        CORE FILE SIZE :0/INFINITE
        NUMBER OF FILES :1048576/1048576
        LOCKED MEMORY :1012658176/1012658176
        ADDRESS SPACE :Infinite/INFINITE
============================================================================
*/
#include<stdio.h>
#include<sys/resource.h>

int main()
{
	struct rlimit limit;
	int res;
	res=RLIMIT_CPU;
	if(getrlimit(res,&limit)==0)
	{
		printf("CPU TIME :");
		if(limit.rlim_cur==RLIM_INFINITY)
			printf("Infinite/");
		else printf("%ld/",limit.rlim_cur);
        	if (limit.rlim_max == RLIM_INFINITY) 
            		printf("INFINITE\n");
		else printf("%ld\n",limit.rlim_max);
        }
	//
	res=RLIMIT_FSIZE;
	if(getrlimit(res,&limit)==0)
	{
		printf("FILE SIZE :");
                if(limit.rlim_cur==RLIM_INFINITY)
                        printf("Infinite/");
                else printf("%ld/",limit.rlim_cur);
                if (limit.rlim_max == RLIM_INFINITY)
                        printf("INFINITE\n");
                else printf("%ld\n",limit.rlim_max);
        }
	res=RLIMIT_NPROC;
	if(getrlimit(res,&limit)==0)
        {
		printf("NUMBER OF PROCESS :");
                if(limit.rlim_cur==RLIM_INFINITY)
                        printf("Infinite/");
                else printf("%ld/",limit.rlim_cur);
                if (limit.rlim_max == RLIM_INFINITY)
                        printf("INFINITE\n");
                else printf("%ld\n",limit.rlim_max);
        }
	res=RLIMIT_DATA;
	if(getrlimit(res,&limit)==0)
        {
		printf("DATA(in bytes) :");
                if(limit.rlim_cur==RLIM_INFINITY)
                        printf("Infinite/");
                else printf("%ld/",limit.rlim_cur);
                if (limit.rlim_max == RLIM_INFINITY)
                        printf("INFINITE\n");
                else printf("%ld\n",limit.rlim_max);
        }
	res=RLIMIT_STACK;
	if(getrlimit(res,&limit)==0)
        {
		printf("STACK SIZE :");
                if(limit.rlim_cur==RLIM_INFINITY)
                        printf("Infinite/");
                else printf("%ld/",limit.rlim_cur);
                if (limit.rlim_max == RLIM_INFINITY)
                        printf("INFINITE\n");
                else printf("%ld\n",limit.rlim_max);
        }
	res=RLIMIT_CORE;
	if(getrlimit(res,&limit)==0)
        {
		printf("CORE FILE SIZE :");
                if(limit.rlim_cur==RLIM_INFINITY)
                        printf("Infinite/");
                else printf("%ld/",limit.rlim_cur);
                if (limit.rlim_max == RLIM_INFINITY)
                        printf("INFINITE\n");
                else printf("%ld\n",limit.rlim_max);
        }
	res=RLIMIT_NOFILE;
	if(getrlimit(res,&limit)==0)
        {
		printf("NUMBER OF FILES :");
                if(limit.rlim_cur==RLIM_INFINITY)
                        printf("Infinite/");
                else printf("%ld/",limit.rlim_cur);
                if (limit.rlim_max == RLIM_INFINITY)
                        printf("INFINITE\n");
                else printf("%ld\n",limit.rlim_max);
        }
	res=RLIMIT_MEMLOCK;
	if(getrlimit(res,&limit)==0)
        {
		printf("LOCKED MEMORY :");
                if(limit.rlim_cur==RLIM_INFINITY)
                        printf("Infinite/");
                else printf("%ld/",limit.rlim_cur);
                if (limit.rlim_max == RLIM_INFINITY)
                        printf("INFINITE\n");
                else printf("%ld\n",limit.rlim_max);
        }
	res=RLIMIT_AS;
	if(getrlimit(res,&limit)==0)
        {
		printf("ADDRESS SPACE :");
                if(limit.rlim_cur==RLIM_INFINITY)
                        printf("Infinite/");
                else printf("%ld/",limit.rlim_cur);
                if (limit.rlim_max == RLIM_INFINITY)
                        printf("INFINITE\n");
                else printf("%ld\n",limit.rlim_max);
        }



	return 0;
}
