/*
============================================================================
Name : 34bclient

Author : Pulkit Goyal

Description : Write a program to create a concurrent server use pthread_create.
Date:1 Oct,2025

Output: 
    pulkit@pulkit-HP-250-G7-Notebook-PC:~/Documents/SS/Ass2/34/34b$ ./34
    Server response: Hello from server thread 136986836858560
    pulkit@pulkit-HP-250-G7-Notebook-PC:~/Documents/SS/Ass2/34/34b$ ./34
    Server response: Hello from server thread 136986836858560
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
    char message[1024];
    char buffer[1024] = {0};
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
    
    connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    
    sprintf(message, "Hello from client %d", getpid());
    send(sock, message, strlen(message), 0);
    
    read(sock, buffer, 1024);
    printf("Server response: %s\n", buffer);
    
    close(sock);
    return 0;
}