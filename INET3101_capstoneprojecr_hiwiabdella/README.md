# Hair Braiding Management System
This project is a Hair Braiding Appointment Management System that allows clients and braiders to add, view, update, delete, and search appointments. It also supports saving data using a GDBM database and includes a networking version using a TCP client and server.
## Features
- Add new hair braiding appointments  
- View all appointments in a clean list  
- Update appointment information  
- Delete appointments  
- Search appointments  
- Save appointment data using a GDBM database  
- Connect over the network using a TCP client and server  
- Simple and easy-to-read C code  
## File Structure
- main.c – Main program with menu system  
- calendar_functions.c – Functions for adding, viewing, updating, deleting, and searching appointments  
- calendar.h – Header file with struct and function declarations  
- server.c – Server program for networking version  
- client.c – Client program for networking version  
- Makefile – Build file for compiling everything  
- appointments.db– Database file (auto‑generated)  
## Appointment Fields
Each appointment includes:
- Client name  
- Date  
- Time  
- Style  
- Duration  
## Menu Options
```text
=== Hair Braiding Appointment Management ===
1. Add Appointment
2. View Appointments
3. Update Appointment
4. Delete Appointment
5. Search Appointments
6. Exit
```
## Network Menu
```text
=== Network Appointment Manager ===
1. Add Appointment
2. View Appointments
3. Exit
```

## Compilation
Use the Makefile:
make          # Compile all programs
make clean    # Remove compiled files
make server   # Build server
make client   # Build client
## Usage
Run the program:
```bash
./appointment_manager
```
## Pros 
The program is really easy to use, and the menu keeps everything simple and clear. It saves all the appointment data automatically with GDBM, so nothing gets lost. The networking version also works smoothly for adding and viewing appointments. Overall, the code is clean and pretty easy to understand.
## Cons
The program has a few downsides. The networking version only supports adding and viewing appointments, so it can’t update or delete yet. The search is case‑sensitive, and the interface is pretty basic since it’s all text‑based. There are no sorting options, and some error handling could be smoother.
## Demo Video Link 
[Link](https://mediaspace.umn.edu/media/t/1_hfx4aupo)