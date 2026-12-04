.RECIPEPREFIX := >

CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

CPU = -mcpu=cortex-m0plus -mthumb

CFLAGS = $(CPU) -std=c11 -Os -g3 -Wall -Wextra -Werror
CFLAGS += -ffreestanding -fno-builtin
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -fno-unwind-tables -fno-asynchronous-unwind-tables
CFLAGS += -DSTM32G0B1xx
CFLAGS += -IInclude_Core
CFLAGS += -IInclude_G0

LDFLAGS = $(CPU) -nostdlib -T linker.ld
LDFLAGS += -Wl,--gc-sections,-Map=blink.map
LDFLAGS += -Wl,--build-id=none

.PHONY: all flash clean

all: blink.elf blink.bin blink.hex

main.o: main.c
>$(CC) $(CFLAGS) -c main.c -o main.o

startup.o: startup.S
>$(CC) $(CPU) -g3 -c startup.S -o startup.o

blink.elf: startup.o main.o linker.ld
>$(CC) $(LDFLAGS) startup.o main.o -o blink.elf
>$(SIZE) blink.elf

blink.bin: blink.elf
>$(OBJCOPY) -O binary blink.elf blink.bin

blink.hex: blink.elf
>$(OBJCOPY) -O ihex blink.elf blink.hex

flash: blink.elf
>STM32_Programmer_CLI -c port=SWD -w blink.elf -v -rst

clean:
>rm -f main.o startup.o blink.elf blink.bin blink.hex blink.map