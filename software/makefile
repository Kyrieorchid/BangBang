.PHONY: clean
.PHONY: all

CC = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m3 -mthumb -Wall -g -O2
TARGET = Bang_drones
all: $(TARGET)

SUBDIRS = _platform _std_lib app components

SRCS := $(foreach dir, $(SUBDIRS), $(wildcard $(dir)/*.c), $(wildcard $(dir)/*.s))
OBJS := $(SRCS:.c=.o)
OBJS := $(OBJS:.s=.o)

echo: SRCS

$(TARGET): $(OBJS)
# 	$(CC) $(CFLAGS) -o $@ $^s
	echo "link here"

%.o: %.c %.s
	$(CC) $(CFLAGS) -c $^

clean:
	rm -f $(TARGET);
	rm -f ./*.o;
	rm -f ./_platform/*.o;
	rm -f ./_std_lib/*.o;
	rm -f ./app/*.o;
	rm -f ./components/*.o