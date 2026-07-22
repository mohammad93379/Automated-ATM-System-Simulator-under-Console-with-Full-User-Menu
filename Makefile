CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99
TARGET  = atm

SRCS = main.c account.c transaction.c storage.c ui.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c atm.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) accounts.dat

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
