/**
 * @file history.h
 * @brief Command history interface
 */

#ifndef HISTORY_H
#define HISTORY_H

/**
 * @brief Initialize command history
 * @return 0 on success, -1 on error
 */
int init_history(void);

/**
 * @brief Cleanup command history
 */
void cleanup_history(void);

/**
 * @brief Add command to history
 * @param command Command string
 */
void add_to_history(const char *command);

/**
 * @brief Display command history
 */
void print_history(void);

/**
 * @brief Get command from history by index
 * @param index History index (1-based)
 * @return Command string, NULL if not found
 */
const char* get_history_command(int index);

#endif /* HISTORY_H */
