/*
============================================================================
Name : 34bserver

Author : Pulkit Goyal

Description : Write a program to create a concurrent server use pthread_create.
Date:1 Oct,2025

Output: 
    Concurrent server with threads listening on port 8080...
    Thread 136986836858560 received: Hello from client 58705
    Thread 136986836858560 received: Hello from client 58756
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <pthread.h>

void* handle_client(void* arg) {
    int client_socket = *(int*)arg;
    char buffer[1024] = {0};
    char response[1024];
    
    read(client_socket, buffer, 1024);
    printf("Thread %lu received: %s\n", pthread_self(), buffer);
    
    sprintf(response, "Hello from server thread %lu", pthread_self());
    send(client_socket, response, strlen(response), 0);
    
    close(client_socket);
    free(arg);
    return NULL;
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    pthread_t thread_id;
    int *new_sock;
    
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);
    
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 5);
    
    printf("Concurrent server with threads listening on port 8080...\n");
    
    while (1) {
        client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        
        new_sock = malloc(sizeof(int));
        *new_sock = client_socket;
        
        if (pthread_create(&thread_id, NULL, handle_client, (void*)new_sock) < 0) {
            perror("pthread_create failed");
            free(new_sock);
        }
        
        pthread_detach(thread_id);
    }
    
    close(server_fd);
    return 0;
}
