/**
 * @file config.c
 * @brief Configuration file support implementation
 * @author MyShell++ Advanced Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "config.h"

static ShellConfig config = {
    .prompt = "myshell++ $ ",
    .history_size = 1000,
    .enable_colors = 1,
    .enable_autocomplete = 1,
    .enable_scripting = 1,
    .plugin_dir = NULL
};

int load_config(const char *config_file) {
    if (config_file == NULL) {
        // Load from default location
        char *home = getenv("HOME");
        if (home == NULL) return -1;
        
        char path[1024];
        snprintf(path, sizeof(path), "%s/.myshellrc", home);
        config_file = path;
    }
    
    FILE *f = fopen(config_file, "r");
    if (f == NULL) {
        return -1;  // Config file doesn't exist (not an error)
    }
    
    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;
        
        // Skip comments and empty lines
        if (line[0] == '#' || line[0] == '\0') continue;
        
        // Parse key=value
        char *equals = strchr(line, '=');
        if (equals == NULL) continue;
        
        *equals = '\0';
        char *key = line;
        char *value = equals + 1;
        
        // Trim whitespace
        while (*key == ' ' || *key == '\t') key++;
        while (*value == ' ' || *value == '\t') value++;
        
        set_config_value(key, value);
    }
    
    fclose(f);
    return 0;
}

ShellConfig* get_config(void) {
    return &config;
}

int set_config_value(const char *key, const char *value) {
    if (key == NULL || value == NULL) return -1;
    
    if (strcmp(key, "prompt") == 0) {
        if (config.prompt) free(config.prompt);
        config.prompt = strdup(value);
    } else if (strcmp(key, "history_size") == 0) {
        config.history_size = atoi(value);
    } else if (strcmp(key, "enable_colors") == 0) {
        config.enable_colors = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    } else if (strcmp(key, "enable_autocomplete") == 0) {
        config.enable_autocomplete = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    } else if (strcmp(key, "enable_scripting") == 0) {
        config.enable_scripting = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    } else if (strcmp(key, "plugin_dir") == 0) {
        if (config.plugin_dir) free(config.plugin_dir);
        config.plugin_dir = strdup(value);
    } else {
        return -1;  // Unknown key
    }
    
    return 0;
}

const char* get_config_value(const char *key) {
    if (key == NULL) return NULL;
    
    static char buffer[64];
    
    if (strcmp(key, "prompt") == 0) {
        return config.prompt;
    } else if (strcmp(key, "history_size") == 0) {
        snprintf(buffer, sizeof(buffer), "%d", config.history_size);
        return buffer;
    } else if (strcmp(key, "enable_colors") == 0) {
        return config.enable_colors ? "true" : "false";
    } else if (strcmp(key, "enable_autocomplete") == 0) {
        return config.enable_autocomplete ? "true" : "false";
    } else if (strcmp(key, "enable_scripting") == 0) {
        return config.enable_scripting ? "true" : "false";
    } else if (strcmp(key, "plugin_dir") == 0) {
        return config.plugin_dir ? config.plugin_dir : "";
    }
    
    return NULL;
}

int save_config(const char *config_file) {
    if (config_file == NULL) {
        char *home = getenv("HOME");
        if (home == NULL) return -1;
        
        char path[1024];
        snprintf(path, sizeof(path), "%s/.myshellrc", home);
        config_file = path;
    }
    
    FILE *f = fopen(config_file, "w");
    if (f == NULL) {
        perror("fopen");
        return -1;
    }
    
    fprintf(f, "# MyShell++ Configuration File\n\n");
    fprintf(f, "prompt=%s\n", config.prompt ? config.prompt : "myshell++ $ ");
    fprintf(f, "history_size=%d\n", config.history_size);
    fprintf(f, "enable_colors=%s\n", config.enable_colors ? "true" : "false");
    fprintf(f, "enable_autocomplete=%s\n", config.enable_autocomplete ? "true" : "false");
    fprintf(f, "enable_scripting=%s\n", config.enable_scripting ? "true" : "false");
    if (config.plugin_dir) {
        fprintf(f, "plugin_dir=%s\n", config.plugin_dir);
    }
    
    fclose(f);
    return 0;
}

void free_config(void) {
    if (config.prompt) {
        free(config.prompt);
        config.prompt = NULL;
    }
    if (config.plugin_dir) {
        free(config.plugin_dir);
        config.plugin_dir = NULL;
    }
}
