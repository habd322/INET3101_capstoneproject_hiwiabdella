#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
int main()
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9001);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    int status = connect(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    if (status == -1)
    {
        printf("Could not connect to server.\n");
        return 1;
    }
    int choice;
    printf("1. Add Appointment\n");
    printf("2. View Appointments\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    char buffer[255];
    sprintf(buffer, "%d", choice);
    send(sock, buffer, sizeof(buffer), 0);
    if (choice == 1)
    {
        char client[50], date[20], time[20], style[50], duration[10];
        printf("Client: ");
        scanf("%s", client);
        printf("Date: ");
        scanf("%s", date);
        printf("Time: ");
        scanf("%s", time);
        printf("Style: ");
        scanf("%s", style);
        printf("Duration: ");
        scanf("%s", duration);
        send(sock, client, sizeof(client), 0);
        send(sock, date, sizeof(date), 0);
        send(sock, time, sizeof(time), 0);
        send(sock, style, sizeof(style), 0);
        send(sock, duration, sizeof(duration), 0);
    }
    char response[2000];
    recv(sock, response, sizeof(response), 0);
    printf("\nServer Response:\n%s\n", response);
    close(sock);
    return 0;
}
