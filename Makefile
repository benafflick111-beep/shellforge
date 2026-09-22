CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = shellforge

SRC = src/main.c \
      src/history.c \
      src/token.c \
      src/lexer.c \
      src/parser.c \
      src/expand.c \
      src/builtin.c \
      src/executor.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
	rm -f *.o src/*.o

run: $(TARGET)
	./$(TARGET)
