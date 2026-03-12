#include <pigpio.h>
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include "lcm1602a.h"


/*
	PRIVATE FUNCTIONS
*/

static int check_pigpio_initialized(void) {
	// Check if gpioGetMode returns PI_NOT_INITIALISED
	return gpioGetMode(0) != PI_NOT_INITIALISED;
}

static void lcm_pulse_enable(uint8_t enable_pin) {
	// According to documentation enable pin must be high for >450µs
	gpioWrite(enable_pin, 0);
	usleep(1);
	gpioWrite(enable_pin, 1);
	usleep(50);
	gpioWrite(enable_pin, 0);
}

static void lcm_write_4bits(uint8_t value, lcm1602a_t* lcm_context) {
	for (int i = 0; i < 4; i++) {
		gpioWrite(lcm_context->data_pins[4+i], (value >> i) & 1);
	}
	lcm_pulse_enable(lcm_context->enable_pin);
}

static void lcm_write_8bits(uint8_t value, lcm1602a_t* lcm_context) {
	for (int i = 0; i < 8; i++) {
		gpioWrite(lcm_context->data_pins[i], (value >> i) & 1);
	}
	lcm_pulse_enable(lcm_context->enable_pin);
}

static void lcm_write_ddram_addr(uint8_t addr, lcm1602a_t* lcm_context) {
	lcm_command(LCM_SETDDRAM | (addr & 0x7F), lcm_context);
}

// Initializes the display
static void lcm_initialize_display(lcm1602a_t* lcm_context) {
	// Set all pins to output
	gpioSetMode(lcm_context->rs_pin, PI_OUTPUT);
	gpioSetMode(lcm_context->enable_pin, PI_OUTPUT);
	if (lcm_context->is_8bit) {
		gpioSetMode(lcm_context->data_pins[0], PI_OUTPUT);
		gpioSetMode(lcm_context->data_pins[1], PI_OUTPUT);
		gpioSetMode(lcm_context->data_pins[2], PI_OUTPUT);
		gpioSetMode(lcm_context->data_pins[3], PI_OUTPUT);
	}
	gpioSetMode(lcm_context->data_pins[4], PI_OUTPUT);
	gpioSetMode(lcm_context->data_pins[5], PI_OUTPUT);
	gpioSetMode(lcm_context->data_pins[6], PI_OUTPUT);
	gpioSetMode(lcm_context->data_pins[7], PI_OUTPUT);

	// Make sure enable is low
	gpioWrite(lcm_context->enable_pin, 0);

	// Need to wait 15ms after volatge is >4.5v
	usleep(15000);

	// Do initialization sequence for the display

	// This part of the initialiation sequence is different for 8bit and 4bit
	if (lcm_context->is_8bit) {
		// Do function set with interface 8 bits
		lcm_command(LCM_FUNCTIONSET | LCM_DATA8BIT, lcm_context);
		usleep(4200);

		// Do it again
		lcm_command(LCM_FUNCTIONSET | LCM_DATA8BIT, lcm_context);
		usleep(200);

		// Once more for good luck
		lcm_command(LCM_FUNCTIONSET | LCM_DATA8BIT, lcm_context);

		// Finally do function set for real, specify display lines and character font
		lcm_command(LCM_FUNCTIONSET | LCM_DATA8BIT | LCM_2LINE | LCM_8DOTFONT, lcm_context);
	}
	else {
		// This is functionally the same as the above except we only send 4 bytes per command for some of initialization commands

		// Do function set with interface 8 bits
		lcm_write_4bits(0b0011, lcm_context);
		usleep(4200);

		// Do it again
		lcm_write_4bits(0b0011, lcm_context);
		usleep(200);

		// Once more for good luck
		lcm_write_4bits(0b0011, lcm_context);

		// Now we set the interface to 4 bits
		lcm_write_4bits(0b0010, lcm_context);

		// Finally do function set for real, specify display lines and character font
		lcm_command(LCM_FUNCTIONSET | LCM_DATA4BIT | LCM_2LINE | LCM_8DOTFONT, lcm_context);
		usleep(100);
	}

	// Turn off display
	lcm_command(LCM_DISPLAYCTRL | LCM_DISPLAYOFF, lcm_context);
	
	// Clear display
	lcm_command(LCM_CLEARDISPLAY, lcm_context);
	usleep(2000);

	// Set entry mode
	lcm_command(LCM_ENTRYMODESET | LCM_CURSORRIGHT, lcm_context);

	// Enable display
	lcm_command(LCM_DISPLAYCTRL | LCM_DISPLAYON | LCM_CURSORON | LCM_BLINKON, lcm_context);
}

static int lcm_init(uint8_t rs, uint8_t e, uint8_t d0, uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7, lcm1602a_t* out) {
	if (!check_pigpio_initialized()) {
		return -1;
	}
	out->rs_pin = rs;
	out->enable_pin = e;
	out->data_pins[0] = d0;
	out->data_pins[1] = d1;
	out->data_pins[2] = d2;
	out->data_pins[3] = d3;
	out->data_pins[4] = d4;
	out->data_pins[5] = d5;
	out->data_pins[6] = d6;
	out->data_pins[7] = d7;
	lcm_initialize_display(out);
}

/*
	PUBLIC FUNCTIONS
*/

void lcm_command(uint8_t value, lcm1602a_t* lcm_context) {
	if (lcm_context->is_8bit) {
		lcm_write_8bits(value, lcm_context);
	}
	else {
		lcm_write_4bits(value >> 4, lcm_context);
		usleep(1);
		lcm_write_4bits(value & 0xF, lcm_context);
	}
	usleep(50);
}

void lcm_set_cursor_pos(uint8_t x, uint8_t y, lcm1602a_t* lcm_context) {
	lcm_write_ddram_addr(x + y*0x40, lcm_context);
}

void lcm_clear_screen(lcm1602a_t* lcm_context) {
	lcm_command(LCM_CLEARDISPLAY, lcm_context);
	usleep(2000);
}

void lcm_return_home(lcm1602a_t* lcm_context) {
	lcm_command(LCM_RETURNHOME, lcm_context);
	usleep(2000);
}

void lcm_printchar(uint8_t value, lcm1602a_t* lcm_context) {
	gpioWrite(lcm_context->rs_pin, 1);
	lcm_command(value, lcm_context);
	gpioWrite(lcm_context->rs_pin, 0);
}

void lcm_printstr(char* string, lcm1602a_t* lcm_context) {
	char c;
	while ((c = *string++)) {
		lcm_printchar(c, lcm_context);
	}
}

void lcm_shift_display_left(lcm1602a_t* lcm_context) {
	lcm_command(LCM_CURSORDISPLAYMOVE | LCM_MOVELEFT | LCM_MOVEDISPLAY, lcm_context);
}

void lcm_shift_display_right(lcm1602a_t* lcm_context) {
	lcm_command(LCM_CURSORDISPLAYMOVE | LCM_MOVERIGHT | LCM_MOVEDISPLAY, lcm_context);
}

void lcm_shift_cursor_left(lcm1602a_t* lcm_context) {
	lcm_command(LCM_CURSORDISPLAYMOVE | LCM_MOVELEFT | LCM_MOVECURSOR, lcm_context);
}

void lcm_shift_cursor_right(lcm1602a_t* lcm_context) {
	lcm_command(LCM_CURSORDISPLAYMOVE | LCM_MOVERIGHT | LCM_MOVECURSOR, lcm_context);
}

int lcm_init8bit(uint8_t rs, uint8_t e, uint8_t d0, uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7, lcm1602a_t* out) {
	out->is_8bit = true;
	return lcm_init(rs, e, d0, d1, d2, d3, d4, d5, d6, d7, out);
}

int lcm_init4bit(uint8_t rs, uint8_t e, uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7, lcm1602a_t* out) {
	out->is_8bit = false;
	return lcm_init(rs, e, 255, 255, 255, 255, d4, d5, d6, d7, out);
}