CC=g++
CFLAGS=-std=c++17 -Wall -Wextra -Wpedantic -Iinclude -pthread
OBJS=$(wildcard src/*.o)
EXECUTABLE=async-epoll-kqueue-net-server

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJS)			xx=$(patsubst %,src/%,$@); $(CC) -o $@ $^ -lpthread; rm -rf xx;

%.o: %.cpp
	$(CC) -c -o $@ $< $(CFLAGS)

clean:
	rm -f $(EXECUTABLE) $(OBJS)