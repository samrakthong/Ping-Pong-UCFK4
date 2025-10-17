# File:    Makefile
# Authors: Luke Stoltenberg (lst143), Sam Rakthong (tra86)
# Date:    15 October 2025
# Description:  
#		   Makefile for compiling, linking, cleaning, and programming
#          the Pong game on the UCFK4 board (ATmega32u2).
#
#          Targets:
#          - all:      Build the complete game executable (game.out)
#          - clean:    Remove all object files, hex files, and output files
#          - program:  Flash the game.hex to the ATmega32u2 board via dfu-programmer
#
# Notes:
# - Uses avr-gcc for compilation and avr-objcopy for generating .hex files
# - Includes all dependencies for drivers, utils, and game source files


# Compiler and Tools
CC = avr-gcc
CFLAGS = -mmcu=atmega32u2 -Os -Wall -Wstrict-prototypes -Wextra -g -I. -I../../utils -I../../fonts -I../../drivers -I../../drivers/avr
OBJCOPY = avr-objcopy
SIZE = avr-size
DEL = rm

# Default target: build complete game
all: game.out

# Compile individual source files into object files
system.o: ../../drivers/avr/system.c ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

navswitch.o: ../../drivers/navswitch.c ../../drivers/navswitch.h ../../drivers/avr/system.h \
			../../drivers/avr/delay.h ../../drivers/avr/pio.h
	$(CC) -c $(CFLAGS) $< -o $@

pio.o: ../../drivers/avr/pio.c ../../drivers/avr/pio.h ../../drivers/avr/system.h 
	$(CC) -c $(CFLAGS) $< -o $@

tinygl.o: ../../utils/tinygl.c ../../utils/tinygl.h ../../drivers/avr/system.h \
			../../drivers/display.h ../../utils/font.h
	$(CC) -c $(CFLAGS) $< -o $@

display.o: ../../drivers/display.c ../../drivers/display.h ../../drivers/ledmat.h \
			../../drivers/avr/system.h 
	$(CC) -c $(CFLAGS) $< -o $@

font.o: ../../utils/font.c ../../utils/font.h ../../drivers/avr/system.h 
	$(CC) -c $(CFLAGS) $< -o $@

ledmat.o: ../../drivers/ledmat.c ../../drivers/ledmat.h ../../drivers/avr/pio.h \
			../../drivers/avr/system.h 
	$(CC) -c $(CFLAGS) $< -o $@

pacer.o: ../../utils/pacer.c ../../utils/pacer.h ../../drivers/avr/timer.h \
			../../drivers/avr/system.h 
	$(CC) -c $(CFLAGS) $< -o $@

timer.o: ../../drivers/avr/timer.c ../../drivers/avr/timer.h ../../drivers/avr/system.h 
	$(CC) -c $(CFLAGS) $< -o $@

ir_uart.o: ../../drivers/avr/ir_uart.c ../../drivers/avr/ir_uart.h ../../drivers/avr/system.h 
	$(CC) -c $(CFLAGS) $< -o $@

usart1.o: ../../drivers/avr/usart1.c ../../drivers/avr/usart1.h ../../drivers/avr/system.h 
	$(CC) -c $(CFLAGS) $< -o $@

timer0.o: ../../drivers/avr/timer0.c ../../drivers/avr/system.h ../../drivers/avr/timer0.h
	$(CC) -c $(CFLAGS) $< -o $@

prescale.o: ../../drivers/avr/prescale.c ../../drivers/avr/prescale.h
	$(CC) -c $(CFLAGS) $< -o $@

paddle.o: paddle.c paddle.h ../../drivers/navswitch.h ../../utils/tinygl.h  
	$(CC) -c $(CFLAGS) $< -o $@

ball.o: ball.c ball.h paddle.h ../../utils/tinygl.h
	$(CC) -c $(CFLAGS) $< -o $@

collision.o: collision.c collision.h paddle.h ball.h
	$(CC) -c $(CFLAGS) $< -o $@

communication.o: communication.c communication.h ball.h ../../drivers/avr/ir_uart.h
	$(CC) -c $(CFLAGS) $< -o $@

game.o: game.c paddle.h ball.h collision.h communication.h ../../drivers/avr/system.h \
	../../utils/pacer.h ../../utils/tinygl.h ../../drivers/navswitch.h \
	../../drivers/avr/timer.h ../../drivers/avr/pio.h
	$(CC) -c $(CFLAGS) $< -o $@


# Link object files into the final executable (game.out)
game.out: game.o system.o paddle.o ball.o collision.o communication.o \
			navswitch.o pio.o tinygl.o display.o font.o ledmat.o pacer.o timer.o \
			ir_uart.o usart1.o timer0.o prescale.o
	$(CC) $(CFLAGS) $^ -o $@ -lm
	$(SIZE) $@


# Remove compiled object files and outputs
.PHONY: clean
clean: 
	-$(DEL) *.o *.out *.hex


# Flash the compiled game.hex to the ATmega32u2 board
.PHONY: program
program: game.out
	$(OBJCOPY) -O ihex game.out game.hex
	dfu-programmer atmega32u2 erase
	dfu-programmer atmega32u2 flash game.hex
	dfu-programmer atmega32u2 start
