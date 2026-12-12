CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c17
LDFLAGS = -lm

TARGET = equationsolver
SRC = src/equationsolver.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o

.PHONY: all clean
