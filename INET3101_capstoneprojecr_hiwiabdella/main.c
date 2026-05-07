#include <stdio.h>
#include "calendar.h"
int main()
{
    loadAppointments();
    int choice;
    do
    {
        printf("\n--- Appointment Manager ---\n");
        printf("1. Add Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Update Appointment\n");
        printf("4. Delete Appointment\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n')
            ;
        switch (choice)
        {
        case 1:
            addAppointment();
            break;
        case 2:
            viewAppointments();
            break;
        case 3:
            updateAppointment();
            break;
        case 4:
            deleteAppointment();
            break;
        case 0:
            saveAppointments();
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
