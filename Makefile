
CC = gcc

CFLAGS = -Wall -Wextra -I"C:/msys64/ucrt64/include"
LDFLAGS = -L"C:/msys64/ucrt64/lib" -lraylib -lopengl32 -lgdi32 -lwinmm

TARGET = Chess.exe
SOURCES = FPC.c Chess_Fcts.c

all: $(TARGET)

$(TARGET): $(SOURCES) Chess__Fcts.h
	$(CC) $(SOURCES) -o $(TARGET) $(CFLAGS) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
