CC = gcc
TARGET = main
LIBS = -lm -lgmp

default: $(TARGET).o
all: default

$(TARGET).o: $(TARGET).c
	$(CC) -o $(TARGET).o $(TARGET).c $(LIBS)

run: $(TARGET).o
	./$(TARGET).o

clean:
	rm $(TARGET).o
