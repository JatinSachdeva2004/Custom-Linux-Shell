/**
 * @file aliases.c
 * @brief Command aliases implementation
 * @author MyShell++ Advanced Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aliases.h"

static Alias *alias_list = NULL;

int add_alias(const char *name, const char *command) {
    if (name == NULL || command == NULL) return -1;
    
    // Check if alias exists
    Alias *existing = alias_list;
    while (existing != NULL) {
        if (strcmp(existing->name, name) == 0) {
            // Update existing alias
            free(existing->command);
            existing->command = strdup(command);
            return 0;
        }
        existing = existing->next;
    }
    
    // Create new alias
    Alias *new_alias = (Alias*)malloc(sizeof(Alias));
    if (new_alias == NULL) {
        perror("malloc");
        return -1;
    }
    
    new_alias->name = strdup(name);
    new_alias->command = strdup(command);
    new_alias->next = alias_list;
    alias_list = new_alias;
    
    return 0;
}

const char* get_alias(const char *name) {
    if (name == NULL) return NULL;
    
    Alias *alias = alias_list;
    while (alias != NULL) {
        if (strcmp(alias->name, name) == 0) {
            return alias->command;
        }
        alias = alias->next;
    }
    
    return NULL;
}

int remove_alias(const char *name) {
    if (name == NULL) return -1;
    
    Alias *alias = alias_list;
    Alias *prev = NULL;
    
    while (alias != NULL) {
        if (strcmp(alias->name, name) == 0) {
            if (prev == NULL) {
                alias_list = alias->next;
            } else {
                prev->next = alias->next;
            }
            
            free(alias->name);
            free(alias->command);
            free(alias);
            return 0;
        }
        prev = alias;
        alias = alias->next;
    }
    
    return -1;
}

void list_aliases(void) {
    printf("\n=== Command Aliases ===\n");
    Alias *alias = alias_list;
    while (alias != NULL) {
        printf("  alias %s='%s'\n", alias->name, alias->command);
        alias = alias->next;
    }
    printf("\n");
}

void free_aliases(void) {
    Alias *alias = alias_list;
    while (alias != NULL) {
        Alias *next = alias->next;
        free(alias->name);
        free(alias->command);
        free(alias);
        alias = next;
    }
    alias_list = NULL;
}

char* expand_alias(const char *command) {
    if (command == NULL) return NULL;
    
    // Get first word
    char *cmd_copy = strdup(command);
    char *first_word = strtok(cmd_copy, " \t");
    
    if (first_word == NULL) {
        free(cmd_copy);
        return strdup(command);
    }
    
    // Check if it's an alias
    const char *alias_value = get_alias(first_word);
    if (alias_value == NULL) {
        free(cmd_copy);
        return strdup(command);
    }
    
    // Build expanded command
    const char *rest = command + strlen(first_word);
    while (*rest == ' ' || *rest == '\t') rest++;
    
    size_t len = strlen(alias_value) + strlen(rest) + 2;
    char *expanded = (char*)malloc(len);
    snprintf(expanded, len, "%s %s", alias_value, rest);
    
    free(cmd_copy);
    return expanded;
}
