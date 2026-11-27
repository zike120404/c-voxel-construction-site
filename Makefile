CC ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -O2
TARGET = voxel-site
OBJS = main.o site.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: main.c site.h
	$(CC) $(CFLAGS) -c main.c

site.o: site.c site.h
	$(CC) $(CFLAGS) -c site.c

run: $(TARGET)
	./$(TARGET) --frames 30

blueprint: $(TARGET)
	./$(TARGET) --blueprint

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all run blueprint clean
