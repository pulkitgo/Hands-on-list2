/*
============================================================================
Name : 6

Author : Pulkit Goyal

Description : Write a simple program to create three threads.

Date: 24th Sep 2025

Output:
    
============================================================================
*/
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* func(void* arg) {
    int thread_id = *(int*)arg;
    return NULL;
}

int main() {
    pthread_t threads[3];
    int ids[3] = {1, 2, 3};
    
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, func, &ids[i]);
    }
    
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }
    
    return 0;
}
