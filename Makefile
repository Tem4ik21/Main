CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = stationery
OBJS = main.o stationery.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c stationery.h
	$(CC) $(CFLAGS) -c main.c

stationery.o: stationery.c stationery.h
	$(CC) $(CFLAGS) -c stationery.c

clean:
	rm -f $(OBJS) $(TARGET)
