/**
 * @file shell.h
 * @brief Main shell interface and definitions
 * @author Advanced Shell Project
 */

#ifndef SHELL_H
#define SHELL_H

#include <sys/types.h>

/* Configuration constants */
#define MAX_COMMAND_LENGTH 4096
#define MAX_ARGS 128
#define MAX_PATH_LENGTH 1024
#define PROMPT_FORMAT "myshell> "

/* Shell state structure */
typedef struct {
    char current_dir[MAX_PATH_LENGTH];
    char previous_dir[MAX_PATH_LENGTH];
    int last_exit_status;
    pid_t shell_pid;
    int interactive;
} ShellState;

/* Global shell state */
extern ShellState shell_state;

/**
 * @brief Initialize shell
 * @return 0 on success, -1 on error
 */
int init_shell(void);

/**
 * @brief Main shell loop (REPL)
 */
void shell_loop(void);

/**
 * @brief Cleanup shell resources
 */
void cleanup_shell(void);

/**
 * @brief Display shell prompt
 */
void display_prompt(void);

/**
 * @brief Read command from user
 * @return Pointer to command string (must be freed by caller), NULL on EOF
 */
char* read_command(void);

#endif /* SHELL_H */
