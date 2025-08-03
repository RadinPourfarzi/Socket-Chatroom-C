#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <WinSock2.h>
#include <WS2tcpip.h>

#define PORT                8080
#define true                1==1
#define false               !true
#define MAX_CONNECTIONS     64
#define INTRO_MENU          "\t\t\nSERVER CONNECTED!\n\t(1)\tConnect to Client\n\t(2)\tRequest from Server\n\t(3)\tGroupchat\n"
#define CONNECT_tCLIENTm    "\t\t\nClient[%d]: %d\n"
#define SEPERATOR           "|"

char* returnMenu(int PORTS[MAX_CONNECTIONS], int choice);
int checkStatusCode(char message[]);

int main(void)
{
    SOCKET server_fd;
    struct fd_set readfds;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
    char buffer[1024] = { 0 };
    int err;
    int activity;
    int indexPORTS = 0;
    int clientPORTS[MAX_CONNECTIONS];
    SOCKET new_socket[MAX_CONNECTIONS] = { INVALID_SOCKET };
    SOCKET incoming_socket = 0;
    WORD wVersionRequested;
    WSADATA wsaData;

    wVersionRequested = MAKEWORD(2, 2);

    for(int i = 0; i < MAX_CONNECTIONS; i++) {
        new_socket[i] = INVALID_SOCKET;
    }

    if((err = WSAStartup(wVersionRequested, &wsaData)) != 0) {
        printf("WSAStartup failed with error: %d\n", err);
        return -1;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    printf("%d\n", server_fd);
    if(server_fd < 0) {
        printf("socket failure\n");
        return EXIT_FAILURE;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        printf("bind failed\n");
        return EXIT_FAILURE;
    }

    if (listen(server_fd, 3) < 0) {
        printf("listen\n");
        return EXIT_FAILURE;
    }

    SOCKET max_sd, sd;
    char welcome_message[20];
    strcpy(welcome_message, "Connected!");

    while(true)
    {
        FD_ZERO(&readfds);

        FD_SET(server_fd, &readfds);
        max_sd = server_fd;

        for(int i = 0; i < MAX_CONNECTIONS; i++) {
            sd = new_socket[i];

            if(sd != INVALID_SOCKET) {
                printf("%d\t", INVALID_SOCKET);
                printf("Adding socket %d to readfds\n", sd);
                FD_SET(sd, &readfds);
            }

            if((int)max_sd < (int)sd) {
                printf("Chaning max_sd\nmax_sd = %d -> %d\n", (int)max_sd, (int)sd);
                max_sd = sd;
            }
        }

        activity = select(max_sd + 1, &readfds, NULL, NULL, NULL);

        if(activity == SOCKET_ERROR) {
            printf("Select error! %d - %d\n", activity, WSAGetLastError());
            return EXIT_FAILURE;
        }

        if(__WSAFDIsSet(server_fd, &readfds) != 0) {
            printf("accepting new socket!\n");
            if((incoming_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen)) < 0) {
                printf("Error accepting new socket\n");
                return EXIT_FAILURE;
            }

            getpeername(incoming_socket, (struct sockaddr*)&address, &addrlen);
            clientPORTS[indexPORTS++] = ntohs(address.sin_port);
            printf("clientPORTS[%d]: %d\n", indexPORTS - 1, clientPORTS[indexPORTS-1]);

            send(incoming_socket, returnMenu(clientPORTS, 0), strlen(returnMenu(clientPORTS, 0))+1, 0);

            int tmp = 0;
            for (int i = 0; i < MAX_CONNECTIONS; i++) {
                printf("Incoming_socket: %d, new_socket[%d]: %d\n", incoming_socket, tmp, new_socket[tmp]);
                if (new_socket[i] == INVALID_SOCKET) {
                    new_socket[i] = incoming_socket;
                    tmp = i;
                    printf("Adding to socket list\n");
                    break;
                }
            }

        }

        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            sd = new_socket[i];
            if (__WSAFDIsSet(sd, &readfds) != 0) {
                printf("Checking %d\n", (int)sd);
                if ((err = recv(sd, buffer, 1024, 0)) <= 0) {
                    getpeername(sd, (struct sockaddr*)&address, &addrlen);
                    char *client_ip;

                    client_ip = inet_ntoa(address.sin_addr);
                    printf("Host[%d]: %d || disconected\tIP:%s, port:%d\n", i, (int)sd, client_ip, ntohs(address.sin_port));

                    closesocket(sd);
                    new_socket[i] = INVALID_SOCKET;
                }
                else {
                    buffer[err] = '\0';

                    int choice = atoi(buffer);
                    printf("choice: %d\n", choice);
                    
                    //send(sd, buffer, strlen(buffer)+1, 0);
                    checkStatusCode(buffer);
                    send(sd, returnMenu(clientPORTS, choice), strlen(returnMenu(clientPORTS, choice)), 0);
                }
                printf("err: %d\n", err);
            }
        }
    }

    closesocket(server_fd);

    return 0;
}

int checkStatusCode(char message[])
{
    char* token = strtok(message, SEPERATOR);
    while(token != NULL) {
        printf("%s\n", token);
        token = strtok(NULL, SEPERATOR);
        if(strcmp(token, "intro") == 0) {
            printf("intro\n");
            return 0;
        }
        else if(strcmp(token, "menu") == 0) {
            printf("menu\n");
            return 1;
        }
    }

    return -1;
}

char* returnMenu(int PORTS[MAX_CONNECTIONS], int choice)
{
    char* menu;

    switch(choice) {
        case 1:
            menu = malloc(sizeof(CONNECT_tCLIENTm));
            strcpy(menu, "");
            strcat(menu, CONNECT_tCLIENTm);
            break;
        case 2:
            break;
        case 3:
            break;
        default:
            printf("Sending INTRO\n");
            menu = malloc(sizeof(INTRO_MENU));
            strcpy(menu, "");
            strcat(menu, INTRO_MENU);
            break;
    }

    return menu;
}