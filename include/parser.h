/**
 * @file parser.h
 * @brief Command parsing interface
 */

#ifndef PARSER_H
#define PARSER_H

/* Command structure representing a parsed command */
typedef struct Command {
    char *command;               /* Primary command name */
    char **argv;                  /* Argument vector (NULL-terminated) */
    int argc;                     /* Argument count */
    char *input_file;             /* Input redirection file (<) */
    char *output_file;            /* Output redirection file (>, >>) */
    int append_output;            /* 1 for append (>>), 0 for overwrite (>) */
    int redirect_stderr;          /* 1 to redirect stderr (2>, &>) */
    int background;               /* 1 for background execution (&) */
    struct Command *next;         /* Next command in pipeline (|) */
} Command;

/**
 * @brief Parse command string into Command structure
 * @param input Raw command string
 * @return Pointer to Command structure, NULL on error
 */
Command* parse_command(char *input);

/**
 * @brief Free command structure and all associated memory
 * @param cmd Command to free
 */
void free_command(Command *cmd);

/**
 * @brief Expand environment variables in string
 * @param str String with $VAR references
 * @return Newly allocated string with variables expanded
 */
char* expand_variables(const char *str);

/**
 * @brief Expand wildcards in arguments
 * @param argc Pointer to argument count (updated)
 * @param argv Pointer to argument array (updated)
 * @return 0 on success, -1 on error
 */
int expand_wildcards(int *argc, char ***argv);

#endif /* PARSER_H */
