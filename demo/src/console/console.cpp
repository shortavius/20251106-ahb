#include "console.h"

#include <Arduino.h>


// This defines which Arduino port to use as the CLI.
#define CONSOLE_PORT                        Serial

// This defines the speed of data transfer on the comm port.
#define CONSOLE_BAUDRATE                    115200

// This defines the hex value for the backspace character.
#define CHAR_BS                             0x08u

// This defines the hex value for the carriage return character.
#define CHAR_CR                             0x0Du


// This is used to indicate which position in the string is currently being
// modified.
static uint8_t cmd_byte_pos = 0u;

// This is the command string that we are building up. Need one extra character
// to ensure a null terminated string.
static char cmd_str[CONSOLE_MAX_LINE_SZ + 1] = { 0u };


// This function displays the CLI prompt.
static void display_prompt(void);

// This function performs the deletion of a single character.
static void display_delete_character(void);


void console_cfg(void)
{
    // Prepare the console port for use
    CONSOLE_PORT.begin((long)CONSOLE_BAUDRATE);
}

void console_action(void)
{
    // Check to see if a character had been sent to the board
    if (0 < CONSOLE_PORT.available())
    {
        // Grab a byte out of the receive buffer
        const char in_byte = (char)(0xFF & CONSOLE_PORT.read());

        // Check to see if this is a backspace character
        if ((char)CHAR_BS == in_byte)
        {
            if ((char)0 != cmd_byte_pos)
            {
                display_delete_character();
                cmd_byte_pos--;
                cmd_str[cmd_byte_pos] = (char)0u;
            }
        }
        // Check to see if the character is the return character
        else if ((char)CHAR_CR == in_byte)
        {
            CONSOLE_PORT.print("\r\n");
            CONSOLE_PORT.print("Received Command: ");
            CONSOLE_PORT.println(cmd_str);
            CONSOLE_PORT.print("\r\n");
            (void)memset(
                (void *)&cmd_str,
                0x00,
                (sizeof(char) * CONSOLE_MAX_LINE_SZ));
            cmd_byte_pos = 0u;
            display_prompt();
        }
        // Add the character to the string and echo it back
        else if (((char)0x1F < in_byte) && ((char)0x7F > in_byte))
        {
            if ((char)CONSOLE_MAX_LINE_SZ > cmd_byte_pos)
            {
                cmd_str[cmd_byte_pos] = in_byte;
                cmd_byte_pos++;
                CONSOLE_PORT.print(in_byte);
            }
        }
    }
}

static void display_prompt(void)
{
    CONSOLE_PORT.print("$ ");
}

static void display_delete_character(void)
{
    CONSOLE_PORT.print("\b \b");
}
