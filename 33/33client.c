/*
============================================================================
Name : 33d

Author : Pulkit Goyal

Description : Write a program to communicate between two machines using socket.
Date:1 Oct,2025

Output: Server listening on port 8080...
        Message from client: Hello from client
        Message sent to client
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *message = "Hello from client";
    char buffer[1024] = {0};
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
    
    connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    
    send(sock, message, strlen(message), 0);
    printf("Message sent to server\n");
    
    read(sock, buffer, 1024);
    printf("Message from server: %s\n", buffer);
    
    close(sock);
    
    return 0;
}