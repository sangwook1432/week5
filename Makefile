CC = gcc
OBJECTS = week5.o

w5: $(OBJECTS)
	$(CC) -o pa1 $(OBJECTS) -ledit

week5.o: week5.c
	$(CC) -c week5.c

clean:
	rm -f $(OBJECTS) w5