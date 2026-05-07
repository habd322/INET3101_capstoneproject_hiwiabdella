#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include "calendar.h"
int main()
{
    loadAppointments();
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9001);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    printf("Server is running... waiting for client\n");
    listen(serverSocket, 1);
    int clientSocket = accept(serverSocket, NULL, NULL);
    char buffer[255];
    recv(clientSocket, buffer, sizeof(buffer), 0);
    int choice = atoi(buffer);
    char response[7000];
    response[0] = '\0';
    if (choice == 1)
    {
        struct Appointment a;
        recv(clientSocket, a.client, sizeof(a.client), 0);
        recv(clientSocket, a.date, sizeof(a.date), 0);
        recv(clientSocket, a.time, sizeof(a.time), 0);
        recv(clientSocket, a.style, sizeof(a.style), 0);
        recv(clientSocket, a.duration, sizeof(a.duration), 0);
        appts[count] = a;
        count++;
        saveAppointments();
        strcpy(response, "Appointment added.\n");
    }
    else if (choice == 2)
    {
        for (int i = 0; i < count; i++)
        {
            char line[700];
            sprintf(line,
                    "[%d]\nClient: %s\nDate: %s\nTime: %s\nStyle: %s\nDuration: %s\n\n",
                    i,
                    appts[i].client,
                    appts[i].date,
                    appts[i].time,
                    appts[i].style,
                    appts[i].duration);
            strcat(response, line);
        }
    }
    else
    {
        strcpy(response, "Invalid choice.\n");
    }
    send(clientSocket, response, sizeof(response), 0);
    close(clientSocket);
    close(serverSocket);
    return 0;
}
