/*
============================================================================
Name : 33

Author : Pulkit Goyal

Description : Write a program to communicate between two machines using socket.
Date:1 Oct,2025

Output: 
        Message from client: Hello from client
        Message sent to client
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};
    char *message = "Hello from server";
    
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);
    
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);
    
    printf("Server listening on port 8080...\n");
    
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
    
    read(new_socket, buffer, 1024);
    printf("Message from client: %s\n", buffer);
    
    send(new_socket, message, strlen(message), 0);
    printf("Message sent to client\n");
    
    close(new_socket);
    close(server_fd);
    
    return 0;
}
