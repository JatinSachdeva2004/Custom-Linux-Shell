/**
 * @file builtins.h
 * @brief Built-in command interface
 */

#ifndef BUILTINS_H
#define BUILTINS_H

#include "parser.h"

/**
 * @brief Check if command is a built-in
 * @param cmd Command name
 * @return 1 if built-in, 0 otherwise
 */
int is_builtin(const char *cmd);

/**
 * @brief Execute built-in command
 * @param cmd Command structure
 * @return Exit status
 */
int execute_builtin(Command *cmd);

/* Individual built-in command implementations */
int builtin_cd(int argc, char **argv);
int builtin_pwd(int argc, char **argv);
int builtin_echo(int argc, char **argv);
int builtin_export(int argc, char **argv);
int builtin_unset(int argc, char **argv);
int builtin_env(int argc, char **argv);
int builtin_exit(int argc, char **argv);
int builtin_history(int argc, char **argv);
int builtin_jobs(int argc, char **argv);
int builtin_fg(int argc, char **argv);
int builtin_bg(int argc, char **argv);
int builtin_help(int argc, char **argv);
int builtin_type(int argc, char **argv);
int builtin_which(int argc, char **argv);
int builtin_alias(int argc, char **argv);
int builtin_unalias(int argc, char **argv);

/* MyShell++ Advanced Built-ins */
int builtin_function(int argc, char **argv);
int builtin_var(int argc, char **argv);
int builtin_plugin(int argc, char **argv);
int builtin_config(int argc, char **argv);

#endif /* BUILTINS_H */
