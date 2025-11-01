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

#endif /* CONSOLE_H */
