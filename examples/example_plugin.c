/**
 * @file example_plugin.c
 * @brief Example plugin for MyShell++ demonstrating plugin system
 * @author MyShell++ Advanced Project
 * 
 * To compile:
 * gcc -shared -fPIC -o example_plugin.so example_plugin.c
 * 
 * To load in shell:
 * myshell> plugin load example_plugin.so
 * myshell> hello World
 */

#include <stdio.h>
#include <string.h>

/* Plugin interface structure */
typedef struct {
    const char *name;
    const char *version;
    const char *description;
    int (*init)(void);
    int (*execute)(int argc, char **argv);
    void (*cleanup)(void);
} PluginInterface;

/* Plugin functions */
static int plugin_init(void) {
    printf("[Example Plugin] Initialized successfully!\n");
    return 0;
}

static int plugin_execute(int argc, char **argv) {
    printf("[Example Plugin] Hello");
    for (int i = 1; i < argc; i++) {
        printf(" %s", argv[i]);
    }
    printf("!\n");
    return 0;
}

static void plugin_cleanup(void) {
    printf("[Example Plugin] Cleanup complete\n");
}

/* Plugin interface */
static PluginInterface plugin_interface = {
    .name = "hello",
    .version = "1.0.0",
    .description = "Example hello world plugin",
    .init = plugin_init,
    .execute = plugin_execute,
    .cleanup = plugin_cleanup
};

/* Export function required by MyShell++ */
PluginInterface* get_plugin_interface(void) {
    return &plugin_interface;
}
