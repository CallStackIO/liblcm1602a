#ifndef LCM1602A_H
#define LCM1602A_H

#include <stdbool.h>
#include <stdint.h>

/*
    DEFINES
*/

#define LCM_CLEARDISPLAY 		(1)
#define LCM_RETURNHOME			(1 << 1)
#define LCM_ENTRYMODESET		(1 << 2)
#define LCM_DISPLAYCTRL			(1 << 3)
#define LCM_CURSORDISPLAYMOVE  	(1 << 4)
#define LCM_FUNCTIONSET			(1 << 5)
#define LCM_SETCGRAM			(1 << 6)
#define LCM_SETDDRAM			(1 << 7)

#define LCM_CURSORLEFT			(0)
#define LCM_CURSORRIGHT			(1 << 1)
#define LCM_ENABLESHIFT			(1)
#define LCM_DISABLESHIFT		(0)

#define LCM_DISPLAYON			(1 << 2)
#define LCM_DISPLAYOFF			(0)
#define LCM_CURSORON			(1 << 1)
#define LCM_CURSOROFF 			(0)
#define LCM_BLINKON				(1)
#define LCM_BLINKOFF			(0)

#define LCM_MOVEDISPLAY			(1 << 3)
#define LCM_MOVECURSOR			(0)
#define LCM_MOVERIGHT			(1 << 2)
#define LCM_MOVELEFT			(0)

#define LCM_DATA8BIT			(1 << 4)
#define LCM_DATA4BIT			(0)
#define LCM_2LINE				(1 << 3)
#define LCM_1LINE				(0)
#define LCM_11DOTFONT			(1 << 2)
#define LCM_8DOTFONT			(0)

/*
    TYPES
*/
typedef struct lcm1602a_t {
    uint8_t rs_pin;
    uint8_t enable_pin;
    uint8_t data_pins[8];
    bool    is_8bit;
} lcm1602a_t;


/*
    FUNCTIONS
*/

// Initializes the LCM in 8bit mode
int lcm_init8bit(uint8_t rs, uint8_t e, uint8_t d0, uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7, lcm1602a_t* out);

// Initializes the LCM in 4bit mode
int lcm_init4bit(uint8_t rs, uint8_t e, uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7, lcm1602a_t* out);

// Sets the cursor position
void lcm_set_cursor_pos(uint8_t x, uint8_t y, lcm1602a_t* lcm_context);

// Prints a character to the LCM
void lcm_printchar(uint8_t value, lcm1602a_t* lcm_context);

// Prints a string to the LCM
void lcm_printstr(char* string, lcm1602a_t* lcm_context);

// Shifts the screen left
void lcm_shift_display_left(lcm1602a_t* lcm_context);

// Shifts the screen right
void lcm_shift_display_right(lcm1602a_t* lcm_context);

// Shifts the cursor left
void lcm_shift_cursor_left(lcm1602a_t* lcm_context);

// Shifts the cursor right
void lcm_shift_cursor_right(lcm1602a_t* lcm_context);

// Clears the screen
void lcm_clear_screen(lcm1602a_t* lcm_context);

// Returns the cursor to position 0,0
void lcm_return_home(lcm1602a_t* lcm_context);

// Send a command to the LCM
// value is sent over the data lines
void lcm_command(uint8_t value, lcm1602a_t* lcm_context);


#endif