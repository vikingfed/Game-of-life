CC = gcc
CFLAGS = -Wall -Werror -Wextra -Isrc
LDFLAGS = -lncurses
TARGET = game_of_life
SRCS = src/game_of_life.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f *.o $(TARGET)

rebuild: clean all

run: $(TARGET)
	./$(TARGET)

run-file: $(TARGET)
	./$(TARGET) < $(FILE)

.PHONY: all clean rebuild run run-file

