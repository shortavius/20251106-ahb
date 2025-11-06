#include "console.h"
#include "../cpe/cpe.h"

#include <Arduino.h>


// This defines which Arduino port to use as the CLI.
#define CONSOLE_PORT                        Serial

// This defines the speed of data transfer on the comm port.
#define CONSOLE_BAUDRATE                    115200

// This defines the hex value for the backspace character.
#define CHAR_BS                             0x08

// This defines the hex value for the newline character.
#define CHAR_NL                             0x0A

// This defines the hex value for the carriage return character.
#define CHAR_CR                             0x0D


// This is used to indicate which position in the string is currently being
// modified.
static char * cmd_byte_pos = NULL;

// This is the command string that we are building up. Need one extra character
// to ensure a null terminated string.
static char cmd_str[CONSOLE_MAX_LINE_SZ + 1] = { 0 };

static char line_buff[CONSOLE_MAX_LINE_SZ + 1] = { 0 };


// This function performs the deletion of a single character.
static void display_delete_character(void);

// This function clears the console buffer.
static void console_clr_buffer(void);



void console_cfg(void)
{
    // Prepare the console port for use
    CONSOLE_PORT.begin((long)CONSOLE_BAUDRATE);

    // Clear the current working buffer
    console_clr_buffer();
    cmd_byte_pos = &cmd_str[0];
}

void console_action(void)
{
    // Check to see if a character had been sent to the board
    if (0 < CONSOLE_PORT.available())
    {
        // Grab a byte out of the receive buffer
        const char in_byte = (char)(0xFF & CONSOLE_PORT.read());

        // Check to see if this character doesn't need a response
        if ((char)CHAR_NL == in_byte)
        {
            return;
        }
        // Check to see if the character is the return character
        else if ((char)CHAR_CR == in_byte)
        {
            CONSOLE_PORT.print("\r\n\r\n");
            // Pass data over to command processing engine
            cpe_set_processing_buffer(cmd_str);

            // Clear the current working buffer
            console_clr_buffer();
            cmd_byte_pos = &cmd_str[0];
        }
        // Check to see if this is a backspace character
        else if ((char)CHAR_BS == in_byte)
        {
            if ((cmd_byte_pos - &cmd_str[0]) > 0)
            {
                display_delete_character();
                *cmd_byte_pos-- = '\0';
                *cmd_byte_pos = '\0';
            }
        }
        // Add the character to the string and echo it back
        else if (((char)0x1F < in_byte) && ((char)0x7F > in_byte))
        {
            if ((cmd_byte_pos - &cmd_str[0]) < CONSOLE_MAX_LINE_SZ)
            {
                *cmd_byte_pos++ = in_byte;
                CONSOLE_PORT.print(in_byte);
            }
        }
    }
}

void display_prompt(void)
{
    CONSOLE_PORT.print("\r\n$ ");
}

void display_command_not_found(void)
{
    CONSOLE_PORT.println("[ Error: Command Not Found ]");
}

void display_syntax_error(void)
{
    CONSOLE_PORT.println("[ Error: Syntax ]");
}

void display_text_nl(const char * const text)
{
    CONSOLE_PORT.println(text);
}

void display_text(const char * const text)
{
    CONSOLE_PORT.print(text);
}

char * console_get_line_buff(void)
{
    return &line_buff[0];
}

static void display_delete_character(void)
{
    CONSOLE_PORT.print("\b \b");
}

static void console_clr_buffer(void)
{
    (void)memset(
        (void *)&cmd_str[0],
        '\0',
        (sizeof(char) * CONSOLE_MAX_LINE_SZ));
}
