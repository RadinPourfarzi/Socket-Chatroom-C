#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <WinSock2.h>
#include <WS2tcpip.h>

#define PORT        8080
#define true        1==1
#define false       !true
#define sINTRO      "|intro"
#define sMENU       "|menu"

int main(void)
{
    int status, valread;
    SOCKET client_fd;
    struct sockaddr_in serv_addr;
    char buffer[1024] = { 0 };
    char msg[512];
    int err;
    char statusIN[64];
    WORD wVersionRequested;
    WSADATA wsaData;

    wVersionRequested = MAKEWORD(2, 2);     //No Idea what this does

    //Required for ports on windows, I think
    if((err = WSAStartup(wVersionRequested, &wsaData)) != 0) {
        printf("WSAStartup failed with error: %d\n", err);
        return -1;
    }

    //Initializes the client file descriptor as a socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    printf("%d\n", client_fd);
    if (client_fd < 0) {
        printf("Socket creation error\n");
        return -1;
    }

    //Initializes serv_addr: IP, PORT, INTERNET_PROTOCAL (TCP)
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (inet_addr("127.0.0.1") <= 0) {
        printf("\nInvalid address/Address not supported\n");
        return -1;
    }

    //Connects to server with given IP address
    if ((status = connect(client_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr))) < 0) {
        printf("\nConnection Failed \n");
        return -1;
    }

    //Recieves inital message from server
    valread = recv(client_fd, buffer, sizeof(msg), 0);
    printf("Serverside message: %s\n", buffer);

    //Initializes 'Strings' to base value
    strcpy(buffer, "");
    strcpy(statusIN, sINTRO);

    while(true) {

        printf("Enter message: ");

        fgets(msg, sizeof(msg), stdin);     //reads input
        if ((strlen(msg) > 0) && (msg[strlen(msg) - 1] == '\n')) {
            msg[strlen(msg) - 1] = '\0';
        }
        if(strcmp(msg, "") == 0) {
            break;
        }

        strcat(msg, statusIN);
        send(client_fd, msg, strlen(msg)+1, 0);

        valread = recv(client_fd, buffer, sizeof(msg), 0);

        printf("Serverside message: %s\n", buffer);

        //Clears buffer and message for later use
        strcpy(buffer, "");
        strcpy(msg, "");
    }

    closesocket(client_fd);     //Closes socket

    return 0;
}