CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = appointment_manager
SERVER = server
CLIENT = client
SOURCES = main.c calendar_functions.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET) $(SERVER) $(CLIENT)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -lgdbm -o $(TARGET)

$(SERVER): server.c calendar_functions.c
	$(CC) server.c calendar_functions.c -lgdbm -o $(SERVER)
$(CLIENT): client.c
	$(CC) client.c -o $(CLIENT)

%.o: %.c calendar.h
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJECTS) $(TARGET) $(SERVER) $(CLIENT) \
	appointments.db appointments.db.dir appointments.db.pag
test: $(TARGET)
	./$(TARGET)
.PHONY: all clean test
