#first time using clang for any of my projects
CC ?= $(shell command -v clang || command -v cc || command -v gcc)
CFLAGS += -g -Wall -Wextra -O1 -march=native

all: ./main.c
	$(CC) $(CFLAGS) -o ./uas ./main.c
