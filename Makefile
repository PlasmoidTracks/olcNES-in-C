# Compiler and flags
CC = gcc
CFLAGS = -O2 -Wall -I include/ -L lib/
LIBS = -lraylib -lm -lpthread -ldl -lGL -lX11

# Source and object files
SRC_FILES = src/VRAM.c src/RAM.c src/CARTRIDGE.c src/CONTROLLER.c src/BUS.c src/CPU.c src/PPU.c src/NES.c src/main.c
OBJ_FILES = $(SRC_FILES:.c=.o)

# Output executable
OUTPUT = nes_emulator

# Targets and rules
all: $(OUTPUT)

$(OUTPUT): $(OBJ_FILES)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ_FILES) $(OUTPUT)  # Remove both .o files and the executable
