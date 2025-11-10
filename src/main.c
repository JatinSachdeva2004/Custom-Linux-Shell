/**
 * @file main.c
 * @brief Entry point for custom Linux shell
 * @author Advanced Shell Project
 * @date 2025
 * 
 * This is the main entry point for the custom shell implementation.
 * It initializes the shell, sets up signal handlers, and starts the
 * main shell loop.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "shell.h"
#include "signals.h"
#include "history.h"
#include "scripting.h"
#include "config.h"

/**
 * @brief Print welcome message
 */
void print_welcome() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║          Custom Linux Shell - MyShell v1.0               ║\n");
    printf("╠══════════════════════════════════════════════════════════╣\n");
    printf("║  Advanced shell implementation with:                     ║\n");
    printf("║    • Command execution & built-ins                       ║\n");
    printf("║    • I/O redirection & pipes                             ║\n");
    printf("║    • Background jobs & job control                       ║\n");
    printf("║    • Command history & tab completion                    ║\n");
    printf("║    • Environment variable management                     ║\n");
    printf("║                                                          ║\n");
    printf("║  Type 'help' for commands, 'exit' to quit               ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n");
    printf("\n");
}

/**
 * @brief Print usage information
 * @param prog_name Program name
 */
void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s [options]\n", prog_name);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -c <command>   Execute command and exit\n");
    fprintf(stderr, "  -h, --help     Show this help message\n");
    fprintf(stderr, "  -v, --version  Show version information\n");
    fprintf(stderr, "  -i             Interactive mode (default)\n");
}

/**
 * @brief Print version information
 */
void print_version() {
    printf("MyShell version 1.0\n");
    printf("Custom Linux Shell Implementation\n");
    printf("Built: %s %s\n", __DATE__, __TIME__);
    printf("\n");
    printf("Features:\n");
    printf("  - POSIX-compliant command execution\n");
    printf("  - Pipeline support (|)\n");
    printf("  - I/O redirection (<, >, >>, 2>, &>)\n");
    printf("  - Background processes (&)\n");
    printf("  - Job control (jobs, fg, bg)\n");
    printf("  - Command history with readline\n");
    printf("  - Tab completion\n");
    printf("  - Environment variable management\n");
    printf("  - Signal handling\n");
    printf("  - Wildcard expansion\n");
}

/**
 * @brief Execute command from command-line argument
 * @param command Command string to execute
 * @return Exit status
 */
int execute_command_string(const char *command) {
    // This would integrate with the shell's command execution
    // For now, return success
    printf("Executing: %s\n", command);
    // TODO: Integrate with actual command execution
    return 0;
}

/**
 * @brief Main function
 * @param argc Argument count
 * @param argv Argument vector
 * @return Exit status
 */
int main(int argc, char *argv[]) {
    int interactive = 1;
    char *command = NULL;
    
    // Parse command-line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
        else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            print_version();
            return 0;
        }
        else if (strcmp(argv[i], "-c") == 0) {
            if (i + 1 < argc) {
                command = argv[++i];
                interactive = 0;
            } else {
                fprintf(stderr, "Error: -c requires an argument\n");
                print_usage(argv[0]);
                return 1;
            }
        }
        else if (strcmp(argv[i], "-i") == 0) {
            interactive = 1;
        }
        else {
            fprintf(stderr, "Error: Unknown option '%s'\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }
    
    // Execute single command if -c was used
    if (!interactive && command) {
        return execute_command_string(command);
    }
    
    // Interactive mode
    if (isatty(STDIN_FILENO)) {
        print_welcome();
    }
    
    // Initialize shell components
    if (init_shell() != 0) {
        fprintf(stderr, "Error: Failed to initialize shell\n");
        return 1;
    }
    
    // Set up signal handlers
    setup_signals();
    
    // Initialize command history
    init_history();
    
    // Initialize MyShell++ advanced features
    init_scripting_engine();
    load_config(NULL);  // Load from ~/.myshellrc if exists
    
    // Start main shell loop
    shell_loop();
    
    // Cleanup
    cleanup_shell();
    cleanup_history();
    cleanup_scripting_engine();
    free_config();
    
    printf("\nGoodbye! Thanks for using MyShell.\n");
    
    return 0;
}
