// /**
//  * @file parser.c
//  * @brief Command parsing implementation
//  * @author Advanced Shell Project
//  */

// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <ctype.h>
// #include "parser.h"
// #include "shell.h"

// /**
//  * @brief Check if character is a special operator
//  */
// static int is_operator(char c) {
//     return (c == '|' || c == '<' || c == '>' || c == '&' || c == ';');
// }

// /**
//  * @brief Parse a single command (before pipe)
//  */
// static Command* parse_single_command(char *input) {
//     if (input == NULL || input[0] == '\0') {
//         return NULL;
//     }
    
//     Command *cmd = (Command *)calloc(1, sizeof(Command));
//     if (cmd == NULL) {
//         perror("malloc");
//         return NULL;
//     }
    
//     cmd->argv = (char **)calloc(MAX_ARGS, sizeof(char *));
//     if (cmd->argv == NULL) {
//         perror("malloc");
//         free(cmd);
//         return NULL;
//     }
    
//     char *token;
//     char *saveptr;
//     int i = 0;
    
//     // Duplicate input for tokenization
//     char *input_copy = strdup(input);
//     if (input_copy == NULL) {
//         perror("strdup");
//         free(cmd->argv);
//         free(cmd);
//         return NULL;
//     }
    
//     token = strtok_r(input_copy, " \t\n", &saveptr);
//     while (token != NULL && i < MAX_ARGS - 1) {
//         // Handle output redirection >
//         if (strcmp(token, ">") == 0) {
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             if (token) {
//                 cmd->output_file = strdup(token);
//                 cmd->append_output = 0;
//             }
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             continue;
//         }
//         // Handle append redirection >>
//         else if (strcmp(token, ">>") == 0) {
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             if (token) {
//                 cmd->output_file = strdup(token);
//                 cmd->append_output = 1;
//             }
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             continue;
//         }
//         // Handle input redirection <
//         else if (strcmp(token, "<") == 0) {
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             if (token) {
//                 cmd->input_file = strdup(token);
//             }
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             continue;
//         }
//         // Handle stderr redirection 2>
//         else if (strcmp(token, "2>") == 0) {
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             if (token) {
//                 cmd->output_file = strdup(token);
//                 cmd->redirect_stderr = 1;
//             }
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             continue;
//         }
//         // Handle background &
//         else if (strcmp(token, "&") == 0) {
//             cmd->background = 1;
//             token = strtok_r(NULL, " \t\n", &saveptr);
//             continue;
//         }
        
//         // Regular argument
//         cmd->argv[i] = strdup(token);
//         if (cmd->argv[i] == NULL) {
//             perror("strdup");
//             free_command(cmd);
//             free(input_copy);
//             return NULL;
//         }
//         i++;
//         token = strtok_r(NULL, " \t\n", &saveptr);
//     }
    
//     cmd->argv[i] = NULL;
//     cmd->argc = i;
    
//     if (i > 0) {
//         cmd->command = strdup(cmd->argv[0]);
//     }
    
//     free(input_copy);
//     return cmd;
// }

// /**
//  * @brief Parse input string into Command structure (with pipe support)
//  * @param input Input string from user
//  * @return Allocated Command structure, NULL on error
//  */
// Command* parse_command(char *input) {
//     if (input == NULL || input[0] == '\0') {
//         return NULL;
//     }
    
//     // Check for pipes
//     char *pipe_pos = strchr(input, '|');
//     if (pipe_pos == NULL) {
//         // No pipes, parse as single command
//         return parse_single_command(input);
//     }
    
//     // Parse pipeline
//     Command *first_cmd = NULL;
//     Command *current_cmd = NULL;
    
//     char *input_copy = strdup(input);
//     if (input_copy == NULL) {
//         perror("strdup");
//         return NULL;
//     }
    
//     char *token;
//     char *saveptr;
    
//     token = strtok_r(input_copy, "|", &saveptr);
//     while (token != NULL) {
//         // Trim leading/trailing whitespace
//         while (*token && isspace(*token)) token++;
//         char *end = token + strlen(token) - 1;
//         while (end > token && isspace(*end)) *end-- = '\0';
        
//         Command *cmd = parse_single_command(token);
//         if (cmd == NULL) {
//             free_command(first_cmd);
//             free(input_copy);
//             return NULL;
//         }
        
//         if (first_cmd == NULL) {
//             first_cmd = cmd;
//             current_cmd = cmd;
//         } else {
//             current_cmd->next = cmd;
//             current_cmd = cmd;
//         }
        
//         token = strtok_r(NULL, "|", &saveptr);
//     }
    
//     free(input_copy);
//     return first_cmd;
// }

// /**
//  * @brief Free Command structure and all allocated memory
//  * @param cmd Command structure to free
//  */
// void free_command(Command *cmd) {
//     while (cmd != NULL) {
//         Command *next = cmd->next;
        
//         // Free command string
//         if (cmd->command != NULL) {
//             free(cmd->command);
//         }
        
//         // Free arguments
//         if (cmd->argv != NULL) {
//             for (int i = 0; i < cmd->argc; i++) {
//                 if (cmd->argv[i] != NULL) {
//                     free(cmd->argv[i]);
//                 }
//             }
//             free(cmd->argv);
//         }
        
//         // Free input/output file names
//         if (cmd->input_file != NULL) {
//             free(cmd->input_file);
//         }
//         if (cmd->output_file != NULL) {
//             free(cmd->output_file);
//         }
        
//         free(cmd);
//         cmd = next;
//     }
// }

// /**
//  * @brief Expand environment variables in string
//  * @param str String with $VAR references
//  * @return Newly allocated string with variables expanded
//  */
// char* expand_variables(const char *str) {
//     if (str == NULL) {
//         return NULL;
//     }
    
//     char result[4096] = {0};
//     int result_idx = 0;
    
//     for (int i = 0; str[i] != '\0' && result_idx < 4095; i++) {
//         if (str[i] == '$' && str[i+1] != '\0') {
//             // Extract variable name
//             char varname[256] = {0};
//             int j = 0;
//             i++;  // Skip $
            
//             while (str[i] != '\0' && (isalnum(str[i]) || str[i] == '_') && j < 255) {
//                 varname[j++] = str[i++];
//             }
//             i--;  // Back up one character
//             varname[j] = '\0';
            
//             // Get variable value
//             char *value = getenv(varname);
//             if (value != NULL) {
//                 int len = strlen(value);
//                 if (result_idx + len < 4096) {
//                     strcpy(result + result_idx, value);
//                     result_idx += len;
//                 }
//             }
//         } else {
//             result[result_idx++] = str[i];
//         }
//     }
    
//     result[result_idx] = '\0';
//     return strdup(result);
// }
/**
 * @file parser.c
 * @brief Command parsing implementation
 * @author Advanced Shell Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "parser.h"
#include "shell.h"
#include "scripting.h"

/**
 * @brief Parse a single command (before pipe)
 */
static Command* parse_single_command(char *input) {
    if (input == NULL || input[0] == '\0') {
        return NULL;
    }
    
    Command *cmd = (Command *)calloc(1, sizeof(Command));
    if (cmd == NULL) {
        perror("malloc");
        return NULL;
    }
    
    cmd->argv = (char **)calloc(MAX_ARGS, sizeof(char *));
    if (cmd->argv == NULL) {
        perror("malloc");
        free(cmd);
        return NULL;
    }
    
    char *token;
    char *saveptr;
    int i = 0;
    
    // Duplicate input for tokenization
    char *input_copy = strdup(input);
    if (input_copy == NULL) {
        perror("strdup");
        free(cmd->argv);
        free(cmd);
        return NULL;
    }
    
    token = strtok_r(input_copy, " \t\n", &saveptr);
    while (token != NULL && i < MAX_ARGS - 1) {
        // Handle output redirection >
        if (strcmp(token, ">") == 0) {
            token = strtok_r(NULL, " \t\n", &saveptr);
            if (token) {
                cmd->output_file = strdup(token);
                cmd->append_output = 0;
            }
            token = strtok_r(NULL, " \t\n", &saveptr);
            continue;
        }
        // Handle append redirection >>
        else if (strcmp(token, ">>") == 0) {
            token = strtok_r(NULL, " \t\n", &saveptr);
            if (token) {
                cmd->output_file = strdup(token);
                cmd->append_output = 1;
            }
            token = strtok_r(NULL, " \t\n", &saveptr);
            continue;
        }
        // Handle input redirection <
        else if (strcmp(token, "<") == 0) {
            token = strtok_r(NULL, " \t\n", &saveptr);
            if (token) {
                cmd->input_file = strdup(token);
            }
            token = strtok_r(NULL, " \t\n", &saveptr);
            continue;
        }
        // Handle stderr redirection 2>
        else if (strcmp(token, "2>") == 0) {
            token = strtok_r(NULL, " \t\n", &saveptr);
            if (token) {
                cmd->output_file = strdup(token);
                cmd->redirect_stderr = 1;
            }
            token = strtok_r(NULL, " \t\n", &saveptr);
            continue;
        }
        // Handle background &
        else if (strcmp(token, "&") == 0) {
            cmd->background = 1;
            token = strtok_r(NULL, " \t\n", &saveptr);
            continue;
        }
        
        // Regular argument
        cmd->argv[i] = strdup(token);
        if (cmd->argv[i] == NULL) {
            perror("strdup");
            free_command(cmd);
            free(input_copy);
            return NULL;
        }
        i++;
        token = strtok_r(NULL, " \t\n", &saveptr);
    }
    
    cmd->argv[i] = NULL;
    cmd->argc = i;
    
    if (i > 0) {
        cmd->command = strdup(cmd->argv[0]);
    }
    
    free(input_copy);
    return cmd;
}

/**
 * @brief Parse input string into Command structure (with pipe support)
 * @param input Input string from user
 * @return Allocated Command structure, NULL on error
 */
Command* parse_command(char *input) {
    if (input == NULL || input[0] == '\0') {
        return NULL;
    }
    
    // Check for pipes
    char *pipe_pos = strchr(input, '|');
    if (pipe_pos == NULL) {
        // No pipes, parse as single command
        return parse_single_command(input);
    }
    
    // Parse pipeline
    Command *first_cmd = NULL;
    Command *current_cmd = NULL;
    
    char *input_copy = strdup(input);
    if (input_copy == NULL) {
        perror("strdup");
        return NULL;
    }
    
    char *token;
    char *saveptr;
    
    token = strtok_r(input_copy, "|", &saveptr);
    while (token != NULL) {
        // Trim leading/trailing whitespace
        while (*token && isspace(*token)) token++;
        char *end = token + strlen(token) - 1;
        while (end > token && isspace(*end)) *end-- = '\0';
        
        Command *cmd = parse_single_command(token);
        if (cmd == NULL) {
            free_command(first_cmd);
            free(input_copy);
            return NULL;
        }
        
        if (first_cmd == NULL) {
            first_cmd = cmd;
            current_cmd = cmd;
        } else {
            current_cmd->next = cmd;
            current_cmd = cmd;
        }
        
        token = strtok_r(NULL, "|", &saveptr);
    }
    
    free(input_copy);
    return first_cmd;
}

/**
 * @brief Free Command structure and all allocated memory
 * @param cmd Command structure to free
 */
void free_command(Command *cmd) {
    while (cmd != NULL) {
        Command *next = cmd->next;
        
        // Free command string
        if (cmd->command != NULL) {
            free(cmd->command);
        }
        
        // Free arguments
        if (cmd->argv != NULL) {
            for (int i = 0; i < cmd->argc; i++) {
                if (cmd->argv[i] != NULL) {
                    free(cmd->argv[i]);
                }
            }
            free(cmd->argv);
        }
        
        // Free input/output file names
        if (cmd->input_file != NULL) {
            free(cmd->input_file);
        }
        if (cmd->output_file != NULL) {
            free(cmd->output_file);
        }
        
        free(cmd);
        cmd = next;
    }
}

/**
 * @brief Expand environment variables in string
 * @param str String with $VAR references
 * @return Newly allocated string with variables expanded
 */
char* expand_variables(const char *str) {
    if (str == NULL) {
        return NULL;
    }
    
    char result[4096] = {0};
    int result_idx = 0;
    
    for (int i = 0; str[i] != '\0' && result_idx < 4095; i++) {
        if (str[i] == '$' && str[i+1] != '\0') {
            // Extract variable name
            char varname[256] = {0};
            int j = 0;
            i++;  // Skip $
            
            while (str[i] != '\0' && (isalnum(str[i]) || str[i] == '_') && j < 255) {
                varname[j++] = str[i++];
            }
            i--;  // Back up one character
            varname[j] = '\0';
            
            // Get variable value - try scripting variables first, then environment
            char *value = NULL;
            ScriptContext *ctx = get_global_context();
            if (ctx != NULL) {
                Variable *var = get_variable(ctx, varname);
                if (var != NULL) {
                    if (var->type == VAR_TYPE_INT) {
                        char int_buf[32];
                        snprintf(int_buf, sizeof(int_buf), "%d", var->value.int_value);
                        int len = strlen(int_buf);
                        if (result_idx + len < 4096) {
                            strcpy(result + result_idx, int_buf);
                            result_idx += len;
                        }
                        continue;
                    } else if (var->type == VAR_TYPE_STRING) {
                        value = var->value.str_value;
                    }
                }
            }
            
            // Fall back to environment variables
            if (value == NULL) {
                value = getenv(varname);
            }
            
            if (value != NULL) {
                int len = strlen(value);
                if (result_idx + len < 4096) {
                    strcpy(result + result_idx, value);
                    result_idx += len;
                }
            }
        } else {
            result[result_idx++] = str[i];
        }
    }
    
    result[result_idx] = '\0';
    return strdup(result);
}
