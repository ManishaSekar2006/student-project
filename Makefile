CC = gcc
BIN = student-project
SOURCES = input.c show.c write.c read.c append.c main.c
OBJECTS = $(SOURCES:.c=.o)

default: $(BIN)
$(BIN): common.h $(OBJECTS)
	$(CC) $(OBJECTS) -o $@
clean:
	rm $(BIN) $(OBJECTS)
help:
	@echo "Please run make $(BIN) or just make"
.PHONY: help clean default
