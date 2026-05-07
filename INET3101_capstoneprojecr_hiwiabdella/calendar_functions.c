#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <gdbm.h>
#include "calendar.h"
void clearInput()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}
struct Appointment appts[MAX_APPTS];
int count = 0;
GDBM_FILE db;

void pack(struct Appointment *a, char *out)
{
    sprintf(out, "%s|%s|%s|%s|%s",
            a->client, a->date, a->time, a->style, a->duration);
}
void unpack(char *in, struct Appointment *a)
{
    sscanf(in, "%49[^|]|%19[^|]|%19[^|]|%49[^|]|%9[^|]",
           a->client, a->date, a->time, a->style, a->duration);
}
void loadAppointments()
{
    db = gdbm_open("appointments.db", 512, GDBM_WRCREAT, 0666, 0);
    if (!db)
    {
        printf("Error opening database.\n");
        return;
    }
    count = 0;
    char keystr[20];
    datum key, value;
    for (int i = 0; i < MAX_APPTS; i++)
    {
        sprintf(keystr, "%d", i);
        key.dptr = keystr;
        key.dsize = strlen(keystr);
        value = gdbm_fetch(db, key);
        if (value.dptr == NULL)
            break;

        unpack(value.dptr, &appts[count]);
        count++;
        free(value.dptr);
    }
}
void saveAppointments()
{
    if (!db)
        return;

    char keystr[20];
    char buffer[200];
    datum key, value;
    for (int i = 0; i < count; i++)
    {
        sprintf(keystr, "%d", i);
        key.dptr = keystr;
        key.dsize = strlen(keystr);
        pack(&appts[i], buffer);
        value.dptr = buffer;
        value.dsize = strlen(buffer);
        gdbm_store(db, key, value, GDBM_REPLACE);
    }
}
void addAppointment()
{
    if (count >= MAX_APPTS)
    {
        printf("Database full.\n");
        return;
    }
    clearInput();
    printf("Client: ");
    fgets(appts[count].client, sizeof(appts[count].client), stdin);
    appts[count].client[strcspn(appts[count].client, "\n")] = 0;
    printf("Date: ");
    fgets(appts[count].date, sizeof(appts[count].date), stdin);
    appts[count].date[strcspn(appts[count].date, "\n")] = 0;
    printf("Time: ");
    fgets(appts[count].time, sizeof(appts[count].time), stdin);
    appts[count].time[strcspn(appts[count].time, "\n")] = 0;
    printf("Style: ");
    fgets(appts[count].style, sizeof(appts[count].style), stdin);
    appts[count].style[strcspn(appts[count].style, "\n")] = 0;
    printf("Duration: ");
    fgets(appts[count].duration, sizeof(appts[count].duration), stdin);
    appts[count].duration[strcspn(appts[count].duration, "\n")] = 0;
    count++;
    saveAppointments();
}
void viewAppointments()
{
    for (int i = 0; i < count; i++)
    {
        printf("\n[%d]\n", i);
        printf("Client: %s\n", appts[i].client);
        printf("Date: %s\n", appts[i].date);
        printf("Time: %s\n", appts[i].time);
        printf("Style: %s\n", appts[i].style);
        printf("Duration: %s\n", appts[i].duration);
    }
}
void updateAppointment()
{
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);
    while (getchar() != '\n')
        ;
    if (id < 0 || id >= count)
    {
        printf("Invalid ID.\n");
        return;
    }
    printf("New client: ");
    fgets(appts[id].client, sizeof(appts[id].client), stdin);
    appts[id].client[strcspn(appts[id].client, "\n")] = 0;
    printf("New date: ");
    fgets(appts[id].date, sizeof(appts[id].date), stdin);
    appts[id].date[strcspn(appts[id].date, "\n")] = 0;
    printf("New time: ");
    fgets(appts[id].time, sizeof(appts[id].time), stdin);
    appts[id].time[strcspn(appts[id].time, "\n")] = 0;
    printf("New style: ");
    fgets(appts[id].style, sizeof(appts[id].style), stdin);
    appts[id].style[strcspn(appts[id].style, "\n")] = 0;
    printf("New duration: ");
    fgets(appts[id].duration, sizeof(appts[id].duration), stdin);
    appts[id].duration[strcspn(appts[id].duration, "\n")] = 0;
    saveAppointments();
}

void deleteAppointment()
{
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    if (id < 0 || id >= count)
    {
        printf("Invalid ID.\n");
        return;
    }
    for (int i = id; i < count - 1; i++)
    {
        appts[i] = appts[i + 1];
    }
    count--;
    saveAppointments();
}
