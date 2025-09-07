CC = clang
CFLAGS = -Wall -Wextra -O2 -framework ApplicationServices

TARGET = mousetrack
SRC = main.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

assembly:
	$(CC) $(CFLAGS) -S $(SRC) -o $(TARGET).s

clean:
	rm -f $(TARGET)