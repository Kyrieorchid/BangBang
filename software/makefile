.PHONY: clean all

SUBDIRS = _platform _std_lib app components

CC = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m3 -mthumb -Wall -g -O2
CFLAGS += $(addprefix -I, $(SUBDIRS))
LFLAGS = -T "./_platform/linker.ld" -nostartfiles -Wl,-Map=$(TARGET).map,--gc-sections
TARGET = Bang_drones
ELF = Bang_drones.elf

all: $(ELF)
	@echo "generate .elf and delete .o"
	rm -f $(C_OBJS)
	rm -f $(A_OBJS)

# Collect sources
C_SRCS := $(foreach dir,$(SUBDIRS),$(wildcard $(dir)/*.c))
A_SRCS := $(foreach dir,$(SUBDIRS),$(wildcard $(dir)/*.s))

# Convert to objects
C_OBJS := $(C_SRCS:.c=.o)
A_OBJS := $(A_SRCS:.s=.o)

# Link
$(ELF): $(C_OBJS) $(A_OBJS)
	@echo "link here"
	$(CC) $(CFLAGS) $(LFLAGS) $^ -o $@

# Compile C
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile ASM
%.o: %.s
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET)
	rm -f *.map
	rm -f *.elf
