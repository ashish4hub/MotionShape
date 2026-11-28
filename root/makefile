# Target MCU
MCU = cortex-m4

# Toolchain
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

# Project Files
TARGET = firmware
SOURCES = startup/startup_stm32f4xx.c startup/system_stm32f4xx.c ../hal/gpio/gpio.c ../hal/timebase/timebase.c ../hal/nvic/nvic.c main.c
OBJECTS = $(SOURCES:.c=.o)

# Flag
CFLAGS = -mcpu=$(MCU) -mthumb -std=c11 -Wall -Wextra -ffreestanding -fdata-sections -ffunction-sections -g3 -Og
LDFLAGS = -T linker/stm32f4xx.ld -nostdlib

# Use .PHONY for targets that aren't actual files
.PHONY: all clean

# Deafult target
all: $(TARGET).elf $(TARGET).hex

$(TARGET).elf: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) $(LDFLAGS) -o $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

# Pattern rule for C files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET).elf $(TARGET).hex