#ifndef CALENDAR_H
#define CALENDAR_H
#define MAX_APPTS 100
struct Appointment
{
    char client[50];
    char date[20];
    char time[20];
    char style[50];
    char duration[10];
};
extern struct Appointment appts[MAX_APPTS];
extern int count;
void loadAppointments();
void saveAppointments();
void addAppointment();
void viewAppointments();
void updateAppointment();
void deleteAppointment();
#endif
