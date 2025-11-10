/**
 * @file shell.c
 * @brief Main shell loop and core functionality implementation
 * @author Advanced Shell Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "shell.h"
#include "parser.h"
#include "executor.h"
#include "jobs.h"
#include "aliases.h"
#include "scripting.h"

/* Global shell state */
ShellState shell_state;

/**
 * @brief Initialize shell state and environment
 * @return 0 on success, -1 on error
 */
int init_shell(void) {
    // Get current working directory
    if (getcwd(shell_state.current_dir, sizeof(shell_state.current_dir)) == NULL) {
        perror("getcwd");
        return -1;
    }
    
    // Initialize previous directory to current
    strncpy(shell_state.previous_dir, shell_state.current_dir, MAX_PATH_LENGTH);
    
    // Set shell PID
    shell_state.shell_pid = getpid();
    
    // Set initial exit status
    shell_state.last_exit_status = 0;
    
    // Check if running interactively
    shell_state.interactive = isatty(STDIN_FILENO);
    
    return 0;
}

/**
 * @brief Display colorized prompt with current directory
 */
void display_prompt(void) {
    if (!shell_state.interactive) {
        return;
    }
    
    // Get current directory for prompt
    char cwd[MAX_PATH_LENGTH];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        strncpy(shell_state.current_dir, cwd, MAX_PATH_LENGTH);
        shell_state.current_dir[MAX_PATH_LENGTH - 1] = '\0';
    }
}

/**
 * @brief Read command with readline (supports history & completion)
 * @return Allocated string with command, NULL on EOF
 */
char* read_command(void) {
    char prompt[MAX_PATH_LENGTH + 50];  // Large enough for path + formatting
    
    // Build prompt
    if (shell_state.interactive) {
        char cwd[MAX_PATH_LENGTH];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            char *home = getenv("HOME");
            char *display_path = cwd;
            
            // Replace home with ~
            if (home && strncmp(cwd, home, strlen(home)) == 0) {
                static char path_with_tilde[MAX_PATH_LENGTH];
                snprintf(path_with_tilde, sizeof(path_with_tilde),
                         "~%s", cwd + strlen(home));
                display_path = path_with_tilde;
            }
            
            snprintf(prompt, sizeof(prompt), "\033[1;32mmyshell\033[0m:\033[1;34m%s\033[0m$ ", 
                     display_path);
        } else {
            snprintf(prompt, sizeof(prompt), "myshell$ ");
        }
    } else {
        prompt[0] = '\0';
    }
    
    // Read line with readline (enables history and completion)
    char *line = readline(prompt);
    
    // Check for EOF (Ctrl+D)
    if (line == NULL) {
        return NULL;
    }
    
    // Add non-empty commands to history
    if (line[0] != '\0') {
        add_history(line);
    }
    
    return line;
}

/**
 * @brief Main shell loop - Read-Eval-Print Loop (REPL)
 */
void shell_loop(void) {
    char *input = NULL;
    Command *cmd = NULL;
    
    while (1) {
        // Check for completed background jobs
        check_jobs();
        
        // Read command
        input = read_command();
        
        // Check for EOF (Ctrl+D)
        if (input == NULL) {
            printf("\n");
            break;
        }
        
        // Skip empty commands
        if (input[0] == '\0' || strspn(input, " \t\n") == strlen(input)) {
            free(input);
            continue;
        }
        
        // Expand aliases
        char *expanded = expand_alias(input);
        if (expanded != NULL) {
            free(input);
            input = expanded;
        }
        
        // Expand variables
        char *vars_expanded = expand_variables(input);
        if (vars_expanded != NULL) {
            free(input);
            input = vars_expanded;
        }
        
        // Parse command
        cmd = parse_command(input);
        if (cmd == NULL) {
            // Parse error - message already printed by parser
            free(input);
            continue;
        }
        
        // Execute command
        int status = execute_command(cmd);
        shell_state.last_exit_status = status;
        
        // Cleanup
        free_command(cmd);
        free(input);
    }
}

/**
 * @brief Cleanup shell resources
 */
void cleanup_shell(void) {
    // Cleanup any remaining jobs
    cleanup_jobs();
    
    // Clear readline history
    clear_history();
}
