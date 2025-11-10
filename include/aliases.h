/**
 * @file aliases.h
 * @brief Command aliases and macros support
 * @author MyShell++ Advanced Project
 */

#ifndef ALIASES_H
#define ALIASES_H

/* Alias structure */
typedef struct Alias {
    char *name;
    char *command;
    struct Alias *next;
} Alias;

/* Alias management */
int add_alias(const char *name, const char *command);
const char* get_alias(const char *name);
int remove_alias(const char *name);
void list_aliases(void);
void free_aliases(void);

/* Expand alias in command */
char* expand_alias(const char *command);

#endif /* ALIASES_H */
