CC = g++
CFLAGS = -Iinclude -std=c++11 -Wall -Wextra
SRC = src/main.cpp src/Client.cpp src/CommandHandler.cpp src/Network.cpp src/Utils.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = voicechat-client

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $@ $^

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean