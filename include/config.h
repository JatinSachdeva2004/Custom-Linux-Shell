/**
 * @file config.h
 * @brief Configuration file support (.myshellrc)
 * @author MyShell++ Advanced Project
 */

#ifndef CONFIG_H
#define CONFIG_H

/* Configuration structure */
typedef struct ShellConfig {
    char *prompt;
    int history_size;
    int enable_colors;
    int enable_autocomplete;
    int enable_scripting;
    char *plugin_dir;
} ShellConfig;

/* Load configuration from file */
int load_config(const char *config_file);

/* Get configuration */
ShellConfig* get_config(void);

/* Set configuration value */
int set_config_value(const char *key, const char *value);

/* Get configuration value */
const char* get_config_value(const char *key);

/* Save configuration to file */
int save_config(const char *config_file);

/* Free configuration */
void free_config(void);

#endif /* CONFIG_H */
