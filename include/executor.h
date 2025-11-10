// /**
//  * @file executor.h
//  * @brief Command execution interface
//  */

// #ifndef EXECUTOR_H
// #define EXECUTOR_H

// #include "parser.h"

// /**
//  * @brief Execute a parsed command
//  * @param cmd Command structure to execute
//  * @return Exit status of command
//  */
// int execute_command(Command *cmd);

// /**
//  * @brief Execute external command
//  * @param cmd Command to execute
//  * @return Exit status
//  */
// int execute_external(Command *cmd);

// /**
//  * @brief Execute pipeline of commands
//  * @param cmd First command in pipeline
//  * @return Exit status of last command
//  */
// int execute_pipeline(Command *cmd);

// /**
//  * @brief Set up I/O redirections for command
//  * @param cmd Command with redirection info
//  * @return 0 on success, -1 on error
//  */
// int setup_redirections(Command *cmd);

// #endif /* EXECUTOR_H */
/**
 * @file executor.h
 * @brief Command execution interface
 */

#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"

/**
 * @brief Execute a parsed command
 * @param cmd Command structure to execute
 * @return Exit status of command
 */
int execute_command(Command *cmd);

#endif /* EXECUTOR_H */
