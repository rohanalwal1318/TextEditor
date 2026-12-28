CC = gcc
CFLAGS = -Wall -Wextra -std=c11

SRC = Src/main.c Utils/text_editor.c Utils/undo.c

OBJ = $(SRC:.c=.o)

TARGET = text_editor

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)