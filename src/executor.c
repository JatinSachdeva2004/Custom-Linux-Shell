/**
 * @file executor.c
 * @brief Command execution implementation
 * @author Advanced Shell Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>
#include "executor.h"
#include "parser.h"
#include "builtins.h"
#include "shell.h"
#include "plugins.h"
#include "aliases.h"

/**
 * @brief Setup I/O redirections for a command
 */
static int setup_redirections(Command *cmd) {
    // Input redirection
    if (cmd->input_file != NULL) {
        int fd = open(cmd->input_file, O_RDONLY);
        if (fd < 0) {
            perror(cmd->input_file);
            return -1;
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }
    
    // Output redirection
    if (cmd->output_file != NULL) {
        int flags = O_WRONLY | O_CREAT;
        flags |= cmd->append_output ? O_APPEND : O_TRUNC;
        int fd = open(cmd->output_file, flags, 0644);
        if (fd < 0) {
            perror(cmd->output_file);
            return -1;
        }
        
        if (cmd->redirect_stderr) {
            dup2(fd, STDERR_FILENO);
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
    
    return 0;
}

/**
 * @brief Execute a single command (no pipes)
 */
static int execute_single_command(Command *cmd) {
    if (cmd == NULL || cmd->command == NULL) {
        return 1;
    }
    
    // Check for built-in commands (execute in current process)
    if (strcmp(cmd->command, "exit") == 0) {
        exit(cmd->argc > 1 ? atoi(cmd->argv[1]) : 0);
    }
    if (strcmp(cmd->command, "cd") == 0) {
        return builtin_cd(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "pwd") == 0) {
        return builtin_pwd(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "echo") == 0) {
        return builtin_echo(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "export") == 0) {
        return builtin_export(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "unset") == 0) {
        return builtin_unset(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "env") == 0) {
        return builtin_env(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "help") == 0) {
        return builtin_help(cmd->argc, cmd->argv);
    }
    // MyShell++ Advanced commands
    if (strcmp(cmd->command, "alias") == 0) {
        return builtin_alias(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "unalias") == 0) {
        return builtin_unalias(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "var") == 0) {
        return builtin_var(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "function") == 0) {
        return builtin_function(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "plugin") == 0) {
        return builtin_plugin(cmd->argc, cmd->argv);
    }
    if (strcmp(cmd->command, "config") == 0) {
        return builtin_config(cmd->argc, cmd->argv);
    }
    
    // Check if it's a loaded plugin
    Plugin *plugin = find_plugin(cmd->command);
    if (plugin != NULL) {
        return execute_plugin(cmd->command, cmd->argc, cmd->argv);
    }
    
    // Fork and execute external command
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    
    if (pid == 0) {
        // Child process
        
        // Setup redirections
        if (setup_redirections(cmd) < 0) {
            exit(1);
        }
        
        // Execute command
        execvp(cmd->command, cmd->argv);
        
        // If execvp returns, it failed
        fprintf(stderr, "myshell: %s: command not found\n", cmd->command);
        exit(127);
    } else {
        // Parent process
        int status;
        
        if (!cmd->background) {
            // Wait for foreground process
            waitpid(pid, &status, 0);
            
            if (WIFEXITED(status)) {
                return WEXITSTATUS(status);
            } else if (WIFSIGNALED(status)) {
                return 128 + WTERMSIG(status);
            }
        } else {
            // Background process
            printf("[Background] PID: %d\n", pid);
            return 0;
        }
    }
    
    return 0;
}

/**
 * @brief Execute a pipeline of commands
 */
static int execute_pipeline(Command *cmd) {
    int num_cmds = 0;
    Command *temp = cmd;
    while (temp != NULL) {
        num_cmds++;
        temp = temp->next;
    }
    
    if (num_cmds == 1) {
        return execute_single_command(cmd);
    }
    
    // Create pipes
    int pipes[num_cmds - 1][2];
    for (int i = 0; i < num_cmds - 1; i++) {
        if (pipe(pipes[i]) < 0) {
            perror("pipe");
            return 1;
        }
    }
    
    // Execute each command in the pipeline
    int cmd_idx = 0;
    temp = cmd;
    pid_t pids[num_cmds];
    
    while (temp != NULL) {
        pids[cmd_idx] = fork();
        
        if (pids[cmd_idx] < 0) {
            perror("fork");
            return 1;
        }
        
        if (pids[cmd_idx] == 0) {
            // Child process
            
            // Setup input from previous pipe
            if (cmd_idx > 0) {
                dup2(pipes[cmd_idx - 1][0], STDIN_FILENO);
            }
            
            // Setup output to next pipe
            if (cmd_idx < num_cmds - 1) {
                dup2(pipes[cmd_idx][1], STDOUT_FILENO);
            }
            
            // Close all pipe file descriptors
            for (int i = 0; i < num_cmds - 1; i++) {
                close(pipes[i][0]);
                close(pipes[i][1]);
            }
            
            // Setup redirections (if any)
            setup_redirections(temp);
            
            // Execute command
            execvp(temp->command, temp->argv);
            fprintf(stderr, "myshell: %s: command not found\n", temp->command);
            exit(127);
        }
        
        temp = temp->next;
        cmd_idx++;
    }
    
    // Close all pipes in parent
    for (int i = 0; i < num_cmds - 1; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
    
    // Wait for all children
    int status = 0;
    for (int i = 0; i < num_cmds; i++) {
        waitpid(pids[i], &status, 0);
    }
    
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    
    return 0;
}

/**
 * @brief Execute a parsed command (main entry point)
 * @param cmd Command structure to execute
 * @return Exit status of the command
 */
int execute_command(Command *cmd) {
    if (cmd == NULL) {
        return 1;
    }
    
    // Check if this is a pipeline
    if (cmd->next != NULL) {
        return execute_pipeline(cmd);
    } else {
        return execute_single_command(cmd);
    }
}
