#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_EVENTS 100
#define MAX_STRING 100
#define DATA_FILE "appointments.txt"

typedef struct
{
    char client_name[MAX_STRING];
    char date[MAX_STRING];
    char time[MAX_STRING];
    char style[MAX_STRING];
    int duration;
} Appointment;
Appointment events[MAX_EVENTS];
int event_count = 0;
void saving_events()
{
    FILE *file = fopen(DATA_FILE, "w");
    if (!file)
        return;

    fprintf(file, "%d\n", event_count);
    for (int i = 0; i < event_count; i++)
    {
        fprintf(file, "%s\n%s\n%s\n%s\n%d\n",
                events[i].client_name,
                events[i].date,
                events[i].time,
                events[i].style,
                events[i].duration);
    }
    fclose(file);
}
void loading_events()
{
    FILE *file = fopen(DATA_FILE, "r");
    if (!file)
        return;

    fscanf(file, "%d\n", &event_count);
    for (int i = 0; i < event_count; i++)
    {
        fgets(events[i].client_name, MAX_STRING, file);
        events[i].client_name[strcspn(events[i].client_name, "\n")] = 0;
        fgets(events[i].date, MAX_STRING, file);
        events[i].date[strcspn(events[i].date, "\n")] = 0;
        fgets(events[i].time, MAX_STRING, file);
        events[i].time[strcspn(events[i].time, "\n")] = 0;
        fgets(events[i].style, MAX_STRING, file);
        events[i].style[strcspn(events[i].style, "\n")] = 0;
        fscanf(file, "%d\n", &events[i].duration);
    }
    fclose(file);
}
void adding_event()
{
    if (event_count >= MAX_EVENTS)
    {
        printf("Calendar full!\n");
        return;
    }
    Appointment *a = &events[event_count];
    printf("Client name: ");
    fgets(a->client_name, MAX_STRING, stdin);
    a->client_name[strcspn(a->client_name, "\n")] = 0;
    printf("Date (YYYY-MM-DD): ");
    fgets(a->date, MAX_STRING, stdin);
    a->date[strcspn(a->date, "\n")] = 0;
    printf("Time (e.g. 2:00 PM): ");
    fgets(a->time, MAX_STRING, stdin);
    a->time[strcspn(a->time, "\n")] = 0;
    printf("Style: ");
    fgets(a->style, MAX_STRING, stdin);
    a->style[strcspn(a->style, "\n")] = 0;
    printf("Duration (minutes): ");
    scanf("%d", &a->duration);
    getchar();
    event_count++;
    saving_events();
    printf("Appointment added successfully!\n");
}
void viewing_events()
{
    if (event_count == 0)
    {
        printf("No appointments scheduled.\n");
        return;
    }
    for (int i = 0; i < event_count; i++)
    {
        printf("\n--- Appointment %d ---\n", i + 1);
        printf("Client: %s\n", events[i].client_name);
        printf("Date: %s\n", events[i].date);
        printf("Time: %s\n", events[i].time);
        printf("Style: %s\n", events[i].style);
        printf("Duration: %d minutes\n", events[i].duration);
    }
}
void updating_event()
{
    if (event_count == 0)
    {
        printf("No appointments to update.\n");
        return;
    }
    int index;
    printf("Enter appointment number (1-%d): ", event_count);
    scanf("%d", &index);
    getchar();
    if (index < 1 || index > event_count)
    {
        printf("Invalid appointment number.\n");
        return;
    }
    Appointment *a = &events[index - 1];
    char temp[MAX_STRING];
    printf("Current client: %s\nNew client (Enter to keep): ", a->client_name);
    fgets(temp, MAX_STRING, stdin);
    if (strlen(temp) > 1)
    {
        temp[strcspn(temp, "\n")] = 0;
        strcpy(a->client_name, temp);
    }
    printf("Current time: %s\nNew time (Enter to keep): ", a->time);
    fgets(temp, MAX_STRING, stdin);
    if (strlen(temp) > 1)
    {
        temp[strcspn(temp, "\n")] = 0;
        strcpy(a->time, temp);
    }
    saving_events();
    printf("Appointment updated successfully!\n");
}
void deleting_event()
{
    if (event_count == 0)
    {
        printf("No appointments to delete.\n");
        return;
    }
    int index;
    printf("Enter appointment number (1-%d): ", event_count);
    scanf("%d", &index);
    getchar();
    if (index < 1 || index > event_count)
    {
        printf("Invalid appointment number.\n");
        return;
    }
    for (int i = index - 1; i < event_count - 1; i++)
    {
        events[i] = events[i + 1];
    }
    event_count--;
    saving_events();
    printf("Appointment deleted successfully!\n");
}
int main()
{
    int choice;
    loading_events();
    while (1)
    {
        printf("\n=== Braiding Appointment Calendar ===\n");
        printf("1. Add Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Update Appointment\n");
        printf("4. Delete Appointment\n");
        printf("5. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice)
        {
        case 1:
            adding_event();
            break;
        case 2:
            viewing_events();
            break;
        case 3:
            updating_event();
            break;
        case 4:
            deleting_event();
            break;
        case 5:
            printf("Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}
