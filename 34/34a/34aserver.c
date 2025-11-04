/*
============================================================================
Name : 34aserver

Author : Pulkit Goyal

Description : Write a program to create a concurrent server using fork
Date:1 Oct,2025

Output: 
    Concurrent server listening on port 8080...
    Child 58075 received: Hello from client 58074
    Child 58118 received: Hello from client 58117
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

void handle_client(int client_socket) {
    char buffer[1024] = {0};
    char response[1024];
    
    read(client_socket, buffer, 1024);
    printf("Child %d received: %s\n", getpid(), buffer);
    
    sprintf(response, "Hello from server process %d", getpid());
    send(client_socket, response, strlen(response), 0);
    
    close(client_socket);
    exit(0);
}

void sigchld_handler(int sig) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    pid_t pid;
    
    signal(SIGCHLD, sigchld_handler);
    
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);
    
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 5);
    
    printf("Concurrent server listening on port 8080...\n");
    
    while (1) {
        client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        
        pid = fork();
        
        if (pid == 0) {
            close(server_fd);
            handle_client(client_socket);
        } else if (pid > 0) {
            close(client_socket);
        } else {
            perror("fork failed");
        }
    }
    
    close(server_fd);
    return 0;
}
