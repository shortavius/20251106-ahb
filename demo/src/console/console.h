#if !defined(CONSOLE_H)
#define CONSOLE_H

// This defines the number of character that will be allowed in a single
// command line.
#define CONSOLE_MAX_LINE_SZ                 80

// This function sets up com port to be used for the CLI.
void console_cfg(void);

// This function performs all the main interactions with what the user sees via
// the com port.
void console_action(void);

// This function displays the command line prompt.
void display_prompt(void);

// This function displays a message indicating that the command wasn't found.
void display_command_not_found(void);

// This function displays a message indicating that there is a problem with the
// command syntax.
void display_syntax_error(void);

// Display some text followed by a new line.
void display_text_nl(const char * const text);

// Display some text without a new line.
void display_text(const char * const text);

// Get access to a single line buffer.
char * console_get_line_buff(void);


#endif /* CONSOLE_H */
