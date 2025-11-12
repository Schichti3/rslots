TARGET = rslots
SRC = $(shell find ./src -name '*.cpp')
INC = $(addprefix -I,$(shell find ./src -type d))
CC = g++
CFLAGS = -Wno-unused-parameter -std=c++20
RAYLIB_FLAGS = -I/usr/include -L/usr/lib -lraylib

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p bin
	$(CC) $(SRC) -o ./bin/$@ $(INC) $(CFLAGS) $(RAYLIB_FLAGS)

clean:
	rm -rf $(TARGET) ./result ./bin

install:
	mkdir -p $(DESTDIR)/bin
	cp ./bin/$(TARGET) $(DESTDIR)/bin
	cp -r ./share $(DESTDIR)/share
