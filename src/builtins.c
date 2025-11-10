/**
 * @file builtins.c
 * @brief Built-in command implementations
 * @author MyShell++ Advanced Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "builtins.h"
#include "shell.h"
#include "scripting.h"
#include "aliases.h"
#include "plugins.h"
#include "config.h"

/**
 * @brief Change directory built-in command
 * @param argc Number of arguments
 * @param argv Argument array
 * @return 0 on success, 1 on error
 */
int builtin_cd(int argc, char **argv) {
    char *target_dir;
    
    if (argc < 2) {
        // No argument - go to home directory
        target_dir = getenv("HOME");
        if (target_dir == NULL) {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
    } else if (strcmp(argv[1], "-") == 0) {
        // cd - : go to previous directory
        target_dir = shell_state.previous_dir;
        if (target_dir[0] == '\0') {
            fprintf(stderr, "cd: OLDPWD not set\n");
            return 1;
        }
    } else {
        target_dir = argv[1];
    }
    
    // Save current directory as previous
    char old_dir[MAX_PATH_LENGTH];
    if (getcwd(old_dir, sizeof(old_dir)) == NULL) {
        perror("getcwd");
        return 1;
    }
    
    // Change directory
    if (chdir(target_dir) != 0) {
        perror("cd");
        return 1;
    }
    
    // Update shell state
    strncpy(shell_state.previous_dir, old_dir, MAX_PATH_LENGTH);
    if (getcwd(shell_state.current_dir, MAX_PATH_LENGTH) == NULL) {
        perror("getcwd");
        return 1;
    }
    
    return 0;
}

/**
 * @brief Print working directory built-in command
 * @param argc Number of arguments
 * @param argv Argument array
 * @return 0 on success, 1 on error
 */
int builtin_pwd(int argc, char **argv) {
    (void)argc;  // Unused
    (void)argv;  // Unused
    
    char cwd[MAX_PATH_LENGTH];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
        return 0;
    } else {
        perror("pwd");
        return 1;
    }
}

/**
 * @brief Echo command built-in
 * @param argc Number of arguments
 * @param argv Argument array
 * @return 0 on success
 */
int builtin_echo(int argc, char **argv) {
    for (int i = 1; i < argc; i++) {
        printf("%s", argv[i]);
        if (i < argc - 1) {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}

/**
 * @brief Export environment variable
 * @param argc Number of arguments
 * @param argv Argument array
 * @return 0 on success, 1 on error
 */
int builtin_export(int argc, char **argv) {
    if (argc < 2) {
        // Display all environment variables
        extern char **environ;
        for (char **env = environ; *env != NULL; env++) {
            printf("export %s\n", *env);
        }
        return 0;
    }
    
    for (int i = 1; i < argc; i++) {
        char *eq = strchr(argv[i], '=');
        if (eq != NULL) {
            *eq = '\0';
            char *name = argv[i];
            char *value = eq + 1;
            
            if (setenv(name, value, 1) != 0) {
                perror("export");
                return 1;
            }
        } else {
            // Just mark for export (already in environment)
            char *value = getenv(argv[i]);
            if (value) {
                setenv(argv[i], value, 1);
            }
        }
    }
    
    return 0;
}

/**
 * @brief Unset environment variable
 * @param argc Number of arguments
 * @param argv Argument array
 * @return 0 on success, 1 on error
 */
int builtin_unset(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "unset: usage: unset VAR...\n");
        return 1;
    }
    
    for (int i = 1; i < argc; i++) {
        if (unsetenv(argv[i]) != 0) {
            perror("unset");
            return 1;
        }
    }
    
    return 0;
}

/**
 * @brief Display environment variables
 * @param argc Number of arguments
 * @param argv Argument array
 * @return 0 on success
 */
int builtin_env(int argc, char **argv) {
    (void)argc;
    (void)argv;
    
    extern char **environ;
    for (char **env = environ; *env != NULL; env++) {
        printf("%s\n", *env);
    }
    
    return 0;
}

/**
 * @brief Display help information
 * @param argc Number of arguments
 * @param argv Argument array
 * @return 0 on success
 */
int builtin_help(int argc, char **argv) {
    (void)argc;
    (void)argv;
    
    printf("\nMyShell - Custom Linux Shell\n");
    printf("============================\n\n");
    printf("Built-in commands:\n");
    printf("  cd <dir>        Change directory\n");
    printf("  pwd             Print working directory\n");
    printf("  echo <text>     Display text\n");
    printf("  export VAR=val  Set environment variable\n");
    printf("  unset VAR       Unset environment variable\n");
    printf("  env             Display all environment variables\n");
    printf("  exit [code]     Exit shell\n");
    printf("  help            Display this help\n");
    printf("\nFeatures:\n");
    printf("  Pipes:          command1 | command2\n");
    printf("  Redirection:    command > file, command < file\n");
    printf("  Background:     command &\n");
    printf("  Variables:      $VAR expansion\n");
    printf("\n");
    
    return 0;
}

/**
 * @brief Stub for history command
 */
int builtin_history(int argc, char **argv) {
    (void)argc;
    (void)argv;
    printf("history: not yet implemented\n");
    return 0;
}

/**
 * @brief Stub for jobs command
 */
int builtin_jobs(int argc, char **argv) {
    (void)argc;
    (void)argv;
    printf("jobs: not yet implemented\n");
    return 0;
}

/**
 * @brief Stub for fg command
 */
int builtin_fg(int argc, char **argv) {
    (void)argc;
    (void)argv;
    printf("fg: not yet implemented\n");
    return 0;
}

/**
 * @brief Stub for bg command
 */
int builtin_bg(int argc, char **argv) {
    (void)argc;
    (void)argv;
    printf("bg: not yet implemented\n");
    return 0;
}

/**
 * @brief Stub for exit command
 */
int builtin_exit(int argc, char **argv) {
    int code = 0;
    if (argc > 1) {
        code = atoi(argv[1]);
    }
    exit(code);
}

/**
 * @brief Stub for type command
 */
int builtin_type(int argc, char **argv) {
    (void)argc;
    (void)argv;
    printf("type: not yet implemented\n");
    return 0;
}

/**
 * @brief Stub for which command
 */
int builtin_which(int argc, char **argv) {
    (void)argc;
    (void)argv;
    printf("which: not yet implemented\n");
    return 0;
}

/**
 * @brief Alias command - MyShell++ Advanced
 */
int builtin_alias(int argc, char **argv) {
    if (argc < 2) {
        list_aliases();
        return 0;
    }
    
    // Parse alias definition: alias name='command'
    char *equals = strchr(argv[1], '=');
    if (equals == NULL) {
        // Show specific alias
        const char *value = get_alias(argv[1]);
        if (value) {
            printf("alias %s='%s'\n", argv[1], value);
        } else {
            printf("alias: %s: not found\n", argv[1]);
            return 1;
        }
        return 0;
    }
    
    // Reconstruct the full command from all remaining arguments
    // because the parser splits on spaces before handling quotes
    char full_command[4096] = {0};
    size_t pos = 0;
    
    // Start with the part after '=' in argv[1]
    *equals = '\0';
    char *name = argv[1];
    char *first_part = equals + 1;
    
    // Remove leading quote if present
    if (first_part[0] == '\'' || first_part[0] == '"') {
        first_part++;
    }
    
    strncpy(full_command, first_part, sizeof(full_command) - 1);
    pos = strlen(full_command);
    
    // Add remaining arguments
    for (int i = 2; i < argc && pos < sizeof(full_command) - 2; i++) {
        if (pos > 0) {
            full_command[pos++] = ' ';
        }
        size_t remaining = sizeof(full_command) - pos - 1;
        size_t written = snprintf(full_command + pos, remaining, "%s", argv[i]);
        if (written < remaining) {
            pos += written;
        } else {
            pos += remaining - 1;
            break;
        }
    }
    full_command[pos] = '\0';
    
    // Remove trailing quote if present
    size_t len = strlen(full_command);
    if (len > 0 && (full_command[len-1] == '\'' || full_command[len-1] == '"')) {
        full_command[len-1] = '\0';
    }
    
    add_alias(name, full_command);
    printf("Alias '%s' set to '%s'\n", name, full_command);
    return 0;
}

/**
 * @brief Unalias command - MyShell++ Advanced
 */
int builtin_unalias(int argc, char **argv) {
    if (argc < 2) {
        printf("unalias: usage: unalias name\n");
        return 1;
    }
    
    if (remove_alias(argv[1]) == 0) {
        printf("Alias '%s' removed\n", argv[1]);
        return 0;
    } else {
        printf("unalias: %s: not found\n", argv[1]);
        return 1;
    }
}

/**
 * @brief Function command - MyShell++ Scripting
 */
int builtin_function(int argc, char **argv) {
    (void)argv;  // Suppress unused warning
    
    if (argc < 2) {
        ScriptContext *ctx = get_global_context();
        if (ctx) {
            print_functions(ctx);
        }
        return 0;
    }
    
    printf("function: use syntax: function name(params) { body }\n");
    return 0;
}

/**
 * @brief Var command - Show/set scripting variables
 */
int builtin_var(int argc, char **argv) {
    ScriptContext *ctx = get_global_context();
    if (ctx == NULL) {
        printf("var: scripting engine not initialized\n");
        return 1;
    }
    
    if (argc < 2) {
        print_variables(ctx);
        return 0;
    }
    
    // Set variable: var name=value
    char *equals = strchr(argv[1], '=');
    if (equals == NULL) {
        // Show specific variable
        Variable *var = get_variable(ctx, argv[1]);
        if (var) {
            printf("%s = ", var->name);
            if (var->type == VAR_TYPE_INT) {
                printf("%d\n", var->value.int_value);
            } else if (var->type == VAR_TYPE_STRING) {
                printf("\"%s\"\n", var->value.str_value);
            }
        } else {
            printf("var: %s: not found\n", argv[1]);
            return 1;
        }
        return 0;
    }
    
    // Reconstruct the full value from all remaining arguments
    // (same issue as with alias - parser splits on spaces before handling quotes)
    char full_value[4096] = {0};
    size_t pos = 0;
    
    *equals = '\0';
    char *name = argv[1];
    char *first_part = equals + 1;
    
    // Remove leading quote if present
    if (first_part[0] == '\'' || first_part[0] == '"') {
        first_part++;
    }
    
    strncpy(full_value, first_part, sizeof(full_value) - 1);
    pos = strlen(full_value);
    
    // Add remaining arguments
    for (int i = 2; i < argc && pos < sizeof(full_value) - 2; i++) {
        if (pos > 0) {
            full_value[pos++] = ' ';
        }
        size_t remaining = sizeof(full_value) - pos - 1;
        size_t written = snprintf(full_value + pos, remaining, "%s", argv[i]);
        if (written < remaining) {
            pos += written;
        } else {
            pos += remaining - 1;
            break;
        }
    }
    full_value[pos] = '\0';
    
    // Remove trailing quote if present
    size_t len = strlen(full_value);
    if (len > 0 && (full_value[len-1] == '\'' || full_value[len-1] == '"')) {
        full_value[len-1] = '\0';
    }
    
    // Try to parse as int
    char *endptr;
    long value_int = strtol(full_value, &endptr, 10);
    
    if (*endptr == '\0' && *full_value != '\0') {
        // It's an integer
        int val = (int)value_int;
        set_variable(ctx, name, VAR_TYPE_INT, &val);
        printf("Variable '%s' set to %d\n", name, val);
    } else {
        // It's a string
        set_variable(ctx, name, VAR_TYPE_STRING, full_value);
        printf("Variable '%s' set to \"%s\"\n", name, full_value);
    }
    
    return 0;
}

/**
 * @brief Plugin command - Manage plugins
 */
int builtin_plugin(int argc, char **argv) {
    if (argc < 2) {
        printf("plugin: usage: plugin <load|unload|list> [args]\n");
        return 1;
    }
    
    if (strcmp(argv[1], "load") == 0) {
        if (argc < 3) {
            printf("plugin load: usage: plugin load <path>\n");
            return 1;
        }
        return load_plugin(argv[2]);
    } else if (strcmp(argv[1], "unload") == 0) {
        if (argc < 3) {
            printf("plugin unload: usage: plugin unload <name>\n");
            return 1;
        }
        return unload_plugin(argv[2]);
    } else if (strcmp(argv[1], "list") == 0) {
        list_plugins();
        return 0;
    } else {
        printf("plugin: unknown command: %s\n", argv[1]);
        return 1;
    }
}

/**
 * @brief Config command - Manage configuration
 */
int builtin_config(int argc, char **argv) {
    if (argc < 2) {
        printf("config: usage: config <get|set|load|save> [args]\n");
        return 1;
    }
    
    if (strcmp(argv[1], "get") == 0) {
        if (argc < 3) {
            printf("config get: usage: config get <key>\n");
            return 1;
        }
        const char *value = get_config_value(argv[2]);
        if (value) {
            printf("%s = %s\n", argv[2], value);
        } else {
            printf("config: %s: not found\n", argv[2]);
            return 1;
        }
    } else if (strcmp(argv[1], "set") == 0) {
        if (argc < 4) {
            printf("config set: usage: config set <key> <value>\n");
            return 1;
        }
        if (set_config_value(argv[2], argv[3]) == 0) {
            printf("Config '%s' set to '%s'\n", argv[2], argv[3]);
        } else {
            printf("config: failed to set %s\n", argv[2]);
            return 1;
        }
    } else if (strcmp(argv[1], "load") == 0) {
        const char *file = argc > 2 ? argv[2] : NULL;
        if (load_config(file) == 0) {
            printf("Configuration loaded\n");
        } else {
            printf("config: failed to load configuration\n");
            return 1;
        }
    } else if (strcmp(argv[1], "save") == 0) {
        const char *file = argc > 2 ? argv[2] : NULL;
        if (save_config(file) == 0) {
            printf("Configuration saved\n");
        } else {
            printf("config: failed to save configuration\n");
            return 1;
        }
    } else {
        printf("config: unknown command: %s\n", argv[1]);
        return 1;
    }
    
    return 0;
}
