/**
 * @file signals.h
 * @brief Signal handling interface
 */

#ifndef SIGNALS_H
#define SIGNALS_H

#include <signal.h>

/**
 * @brief Set up all signal handlers
 */
void setup_signals(void);

/**
 * @brief SIGINT handler (Ctrl+C)
 */
void sigint_handler(int sig);

/**
 * @brief SIGCHLD handler (child process status change)
 */
void sigchld_handler(int sig);

/**
 * @brief SIGTSTP handler (Ctrl+Z)
 */
void sigtstp_handler(int sig);

#endif /* SIGNALS_H */
