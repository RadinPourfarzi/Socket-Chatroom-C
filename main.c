#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <WinSock2.h>
#include <WS2tcpip.h>

#define PORT            8080
#define true            1==1
#define false           !true
#define MAX_CLIENTS     3

int handleClients(char buffer[], int client_socket, int readCode, int* CC)
{
    printf("readcode: %d\n", readCode);
    if(readCode <= 0) {
        printf("%d code returned. Closing...\n", readCode);
        *CC = *CC - 1;
        return true;
    }

    printf("Clientread message: %s\n", buffer);
    send(client_socket, buffer, strlen(buffer)+1, 0); 

    strcpy(buffer, "");
    printf("Serverside message cleared: %s\n", buffer);

    return false;
}

int connectNewClients(int socket_fd, socklen_t addrlen, struct sockaddr_in addr, int* client_index, int* new_socket)
{
    printf("Looking for new client[%d]\n", *client_index);
    if (listen(socket_fd, 3) < 0) {
        printf("listen\n");
        return false;
    }

    if ((*new_socket = accept(socket_fd, (struct sockaddr*)&addr, &addrlen)) < 0) {
        printf("accept error\n");
        return false;
    }

    *client_index++;
    printf("Found client[%d]", *client_index);
    return true;
}

int main(void) 
{
    int server_fd;
    int new_socket[MAX_CLIENTS] = { 0 };
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
    char buffer[1024] = { 0 };
    int err;
    int connectedClients = 0;
    WORD wVersionRequested;
    WSADATA wsaData;

    wVersionRequested = MAKEWORD(2, 2);

    if((err = WSAStartup(wVersionRequested, &wsaData)) != 0) {
        printf("WSAStartup failed with error: %d\n", err);
        return -1;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    printf("%d\n", server_fd);
    if(server_fd < 0) {
        printf("socket failure\n");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        printf("listen\n");
        exit(EXIT_FAILURE);
    }

    if ((new_socket[0] = accept(server_fd, (struct sockaddr*)&address, &addrlen)) < 0) {
        printf("accept error\n");
        exit(EXIT_FAILURE);
    }
    else {
        connectedClients++;
    }
    
    int readCode[MAX_CLIENTS] = { 0 };
    int clientIndex = 1;
    while(true)
    {
        readCode[0] = recv(new_socket[0], buffer, sizeof(buffer), 0);

        if(handleClients(buffer, new_socket[0], readCode[0], &connectedClients)) {
            closesocket(new_socket[0]);
        }
        //if(connectNewClients(server_fd, addrlen, address, &clientIndex, &new_socket[clientIndex]))
        if(connectedClients <= 0) {
            break;
        }
    }

    closesocket(server_fd);

    return 0;
}