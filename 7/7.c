/*
============================================================================
Name : 7

Author : Pulkit Goyal

Description : Write a simple program to print the created thread ids.

Date: 24th Sep 2025

Output:
    Created thread 1 with ID: 127528427583168
    Thread 1 has ID: 127528427583168
    Thread 2 has ID: 127528419190464
    Created thread 2 with ID: 127528419190464
    Created thread 3 with ID: 127528410797760
    Thread 3 has ID: 127528410797760    
============================================================================
*/
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* thread_function(void* arg) {
    int thread_num = *(int*)arg;
    pthread_t thread_id = pthread_self();
    printf("Thread %d has ID: %lu\n", thread_num, thread_id);
    return NULL;
}

int main() {
    pthread_t threads[3];
    int thread_nums[3] = {1, 2, 3};
    
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, thread_function, &thread_nums[i]);
        printf("Created thread %d with ID: %lu\n", i+1, threads[i]);
    }
    
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }
    
    return 0;
}
