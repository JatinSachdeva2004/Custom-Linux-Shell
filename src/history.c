/**
 * @file history.c
 * @brief Command history implementation
 * @author Advanced Shell Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "history.h"

/**
 * @brief Initialize command history
 * @return 0 on success, -1 on error
 */
int init_history(void) {
    // readline's history is automatically initialized
    // We can set history file and size here if needed
    using_history();
    
    // Optionally load history from file
    char *home = getenv("HOME");
    if (home != NULL) {
        char history_file[1024];
        snprintf(history_file, sizeof(history_file), "%s/.myshell_history", home);
        read_history(history_file);
    }
    
    return 0;
}

/**
 * @brief Cleanup command history
 */
void cleanup_history(void) {
    // Save history to file
    char *home = getenv("HOME");
    if (home != NULL) {
        char history_file[1024];
        snprintf(history_file, sizeof(history_file), "%s/.myshell_history", home);
        write_history(history_file);
    }
    
    clear_history();
}

/**
 * @brief Add command to history
 * @param command Command string
 */
void add_to_history(const char *command) {
    if (command != NULL && command[0] != '\0') {
        add_history(command);
    }
}

/**
 * @brief Display command history
 */
void print_history(void) {
    HIST_ENTRY **hist_list = history_list();
    
    if (hist_list == NULL) {
        printf("No history available\n");
        return;
    }
    
    for (int i = 0; hist_list[i] != NULL; i++) {
        printf("%5d  %s\n", i + 1, hist_list[i]->line);
    }
}

/**
 * @brief Get command from history by index
 * @param index History index (1-based)
 * @return Command string, NULL if not found
 */
const char* get_history_command(int index) {
    HIST_ENTRY *entry = history_get(index);
    
    if (entry != NULL) {
        return entry->line;
    }
    
    return NULL;
}
