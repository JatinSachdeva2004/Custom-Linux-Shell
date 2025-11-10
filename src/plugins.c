/**
 * @file plugins.c
 * @brief Dynamic plugin loading system implementation
 * @author MyShell++ Advanced Project
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include "plugins.h"

static Plugin *plugin_list = NULL;

int load_plugin(const char *path) {
    if (path == NULL) return -1;
    
    // Open shared library
    void *handle = dlopen(path, RTLD_LAZY);
    if (handle == NULL) {
        fprintf(stderr, "Failed to load plugin: %s\n", dlerror());
        return -1;
    }
    
    // Get plugin interface (use proper casting to avoid pedantic warnings)
    PluginInterface *(*get_interface)(void);
    *(void **)(&get_interface) = dlsym(handle, "get_plugin_interface");
    
    if (get_interface == NULL) {
        fprintf(stderr, "Invalid plugin: missing get_plugin_interface\n");
        dlclose(handle);
        return -1;
    }
    
    PluginInterface *iface = get_interface();
    if (iface == NULL) {
        fprintf(stderr, "Failed to get plugin interface\n");
        dlclose(handle);
        return -1;
    }
    
    // Check if plugin already loaded
    if (find_plugin(iface->name) != NULL) {
        fprintf(stderr, "Plugin '%s' already loaded\n", iface->name);
        dlclose(handle);
        return -1;
    }
    
    // Create plugin structure
    Plugin *plugin = (Plugin*)malloc(sizeof(Plugin));
    if (plugin == NULL) {
        perror("malloc");
        dlclose(handle);
        return -1;
    }
    
    plugin->name = strdup(iface->name);
    plugin->path = strdup(path);
    plugin->handle = handle;
    plugin->init = iface->init;
    plugin->execute = iface->execute;
    plugin->cleanup = iface->cleanup;
    plugin->next = plugin_list;
    plugin_list = plugin;
    
    // Initialize plugin
    if (plugin->init != NULL) {
        if (plugin->init() != 0) {
            fprintf(stderr, "Plugin '%s' initialization failed\n", plugin->name);
            unload_plugin(plugin->name);
            return -1;
        }
    }
    
    printf("Plugin '%s' loaded successfully (v%s)\n", iface->name, iface->version);
    return 0;
}

int unload_plugin(const char *name) {
    if (name == NULL) return -1;
    
    Plugin *plugin = plugin_list;
    Plugin *prev = NULL;
    
    while (plugin != NULL) {
        if (strcmp(plugin->name, name) == 0) {
            // Call cleanup
            if (plugin->cleanup != NULL) {
                plugin->cleanup();
            }
            
            // Unload library
            if (plugin->handle != NULL) {
                dlclose(plugin->handle);
            }
            
            // Remove from list
            if (prev == NULL) {
                plugin_list = plugin->next;
            } else {
                prev->next = plugin->next;
            }
            
            free(plugin->name);
            free(plugin->path);
            free(plugin);
            
            printf("Plugin '%s' unloaded\n", name);
            return 0;
        }
        prev = plugin;
        plugin = plugin->next;
    }
    
    fprintf(stderr, "Plugin '%s' not found\n", name);
    return -1;
}

Plugin* find_plugin(const char *name) {
    if (name == NULL) return NULL;
    
    Plugin *plugin = plugin_list;
    while (plugin != NULL) {
        if (strcmp(plugin->name, name) == 0) {
            return plugin;
        }
        plugin = plugin->next;
    }
    
    return NULL;
}

void list_plugins(void) {
    printf("\n=== Loaded Plugins ===\n");
    Plugin *plugin = plugin_list;
    int count = 0;
    
    while (plugin != NULL) {
        printf("  [%d] %s (%s)\n", ++count, plugin->name, plugin->path);
        plugin = plugin->next;
    }
    
    if (count == 0) {
        printf("  No plugins loaded\n");
    }
    printf("\n");
}

void unload_all_plugins(void) {
    Plugin *plugin = plugin_list;
    while (plugin != NULL) {
        Plugin *next = plugin->next;
        
        if (plugin->cleanup != NULL) {
            plugin->cleanup();
        }
        
        if (plugin->handle != NULL) {
            dlclose(plugin->handle);
        }
        
        free(plugin->name);
        free(plugin->path);
        free(plugin);
        
        plugin = next;
    }
    plugin_list = NULL;
}

int execute_plugin(const char *name, int argc, char **argv) {
    Plugin *plugin = find_plugin(name);
    if (plugin == NULL) {
        fprintf(stderr, "Plugin '%s' not found\n", name);
        return -1;
    }
    
    if (plugin->execute == NULL) {
        fprintf(stderr, "Plugin '%s' has no execute function\n", name);
        return -1;
    }
    
    return plugin->execute(argc, argv);
}
