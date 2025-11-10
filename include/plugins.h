/**
 * @file plugins.h
 * @brief Dynamic plugin loading system
 * @author MyShell++ Advanced Project
 * 
 * Supports loading .so shared objects at runtime using dlopen()
 */

#ifndef PLUGINS_H
#define PLUGINS_H

#include <dlfcn.h>

/* Plugin structure */
typedef struct Plugin {
    char *name;
    char *path;
    void *handle;           /* dlopen handle */
    int (*init)(void);      /* Plugin init function */
    int (*execute)(int argc, char **argv);  /* Plugin execute function */
    void (*cleanup)(void);  /* Plugin cleanup function */
    struct Plugin *next;
} Plugin;

/* Plugin interface - plugins must implement these */
typedef struct {
    const char *name;
    const char *version;
    const char *description;
    int (*init)(void);
    int (*execute)(int argc, char **argv);
    void (*cleanup)(void);
} PluginInterface;

/* Plugin management */
int load_plugin(const char *path);
int unload_plugin(const char *name);
Plugin* find_plugin(const char *name);
void list_plugins(void);
void unload_all_plugins(void);

/* Execute plugin command */
int execute_plugin(const char *name, int argc, char **argv);

#endif /* PLUGINS_H */
