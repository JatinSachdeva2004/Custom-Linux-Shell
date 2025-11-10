/**
 * @file jobs.c
 * @brief Background job management implementation
 * @author Advanced Shell Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "jobs.h"

/**
 * @brief Check for completed background jobs
 */
void check_jobs(void) {
    int status;
    pid_t pid;
    
    // Non-blocking wait for any child process
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            printf("[Background] Process %d exited with status %d\n", 
                   pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("[Background] Process %d terminated by signal %d\n", 
                   pid, WTERMSIG(status));
        }
    }
}

/**
 * @brief Cleanup all background jobs
 */
void cleanup_jobs(void) {
    int status;
    pid_t pid;
    
    // Wait for all remaining child processes
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        // Just reap the zombies
    }
}
