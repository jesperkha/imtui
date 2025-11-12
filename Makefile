TARGET := app
CC := $(shell command -v clang >/dev/null 2>&1 && echo clang || echo gcc)

ifeq ($(OS), Windows_NT)
	TARGET := $(TARGET).exe
endif

FLAGS = -Wall -Werror -Wpedantic -std=c99 -Iinclude -lncurses
RELEASE_FLAGS = -O3
BINDIR = bin
SRC = test/*.c

all: $(TARGET) 
	./bin/app

release: $(BINDIR)
	$(CC) $(FLAGS) $(RELEASE_FLAGS) -o $(BINDIR)/$(TARGET) $(SRC)

$(TARGET): $(BINDIR)
	$(CC) -o $(BINDIR)/$(TARGET) $(SRC) $(FLAGS)

$(BINDIR):
	mkdir -p $(BINDIR)

clean:
	rm -r $(BINDIR)
