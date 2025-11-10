/**
 * @file signals.c
 * @brief Signal handling implementation
 * @author Advanced Shell Project
 */

#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include "signals.h"

/**
 * @brief SIGINT handler (Ctrl+C)
 * @param sig Signal number
 */
void sigint_handler(int sig) {
    (void)sig;  // Unused
    
    // Print newline and redisplay prompt
    printf("\n");
    fflush(stdout);
}

/**
 * @brief SIGCHLD handler (child process status change)
 * @param sig Signal number
 */
void sigchld_handler(int sig) {
    (void)sig;  // Unused
    
    // Will be handled by check_jobs() in the main loop
}

/**
 * @brief SIGTSTP handler (Ctrl+Z)
 * @param sig Signal number
 */
void sigtstp_handler(int sig) {
    (void)sig;  // Unused
    
    // For now, ignore Ctrl+Z
    printf("\n(To suspend, use job control - not implemented in this version)\n");
    fflush(stdout);
}

/**
 * @brief Set up all signal handlers
 */
void setup_signals(void) {
    struct sigaction sa_int, sa_chld, sa_tstp;
    
    // Setup SIGINT handler (Ctrl+C)
    sa_int.sa_handler = sigint_handler;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa_int, NULL);
    
    // Setup SIGCHLD handler
    sa_chld.sa_handler = sigchld_handler;
    sigemptyset(&sa_chld.sa_mask);
    sa_chld.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa_chld, NULL);
    
    // Setup SIGTSTP handler (Ctrl+Z)
    sa_tstp.sa_handler = sigtstp_handler;
    sigemptyset(&sa_tstp.sa_mask);
    sa_tstp.sa_flags = SA_RESTART;
    sigaction(SIGTSTP, &sa_tstp, NULL);
}
