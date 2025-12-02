# Makefile voor SDL3 Conway's Game of Life

CC      := gcc
CFLAGS  := -std=c99 -Wall -Wextra -Wpedantic -Wconversion 
LDFLAGS :=  -lSDL3 #sdl3 vlag
TARGET  := main
SRC     := main.c engine.c game.c ui.c input.c
OBJ     := $(SRC:.c=.o)
DEPS    := config.h engine.h game.h ui.h input.h

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

rebuild: clean all

.PHONY: all clean rebuild
