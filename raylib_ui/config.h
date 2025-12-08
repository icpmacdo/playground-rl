/*
 * config.h - Configuration File Management
 *
 * A simple INI-style configuration file parser and writer.
 * Supports sections, key-value pairs, and comments.
 *
 * USAGE:
 *   #define CONFIG_IMPLEMENTATION
 *   #include "config.h"
 *
 * FILE FORMAT:
 *   # Comment
 *   ; Also a comment
 *
 *   [section]
 *   key = value
 *   another_key = another value
 *
 *   [another_section]
 *   number = 42
 *   float = 3.14
 *   boolean = true
 *
 * LICENSE: MIT (same as raylib)
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 * CONFIGURATION
 *============================================================================*/

#ifndef CONFIG_MAX_LINE_LENGTH
    #define CONFIG_MAX_LINE_LENGTH 1024
#endif

#ifndef CONFIG_MAX_KEY_LENGTH
    #define CONFIG_MAX_KEY_LENGTH 128
#endif

#ifndef CONFIG_MAX_VALUE_LENGTH
    #define CONFIG_MAX_VALUE_LENGTH 512
#endif

#ifndef CONFIG_MAX_SECTION_LENGTH
    #define CONFIG_MAX_SECTION_LENGTH 64
#endif

/*==============================================================================
 * TYPE DEFINITIONS
 *============================================================================*/

// Forward declarations
typedef struct ConfigEntry ConfigEntry;
typedef struct ConfigSection ConfigSection;
typedef struct Config Config;

// Key-value entry
struct ConfigEntry {
    char *key;
    char *value;
    char *comment;          // Inline comment
    ConfigEntry *next;
};

// Section containing entries
struct ConfigSection {
    char *name;             // NULL for global section (before any [section])
    char *comment;          // Comment above section
    ConfigEntry *entries;
    ConfigSection *next;
};

// Main config structure
struct Config {
    ConfigSection *sections;
    char *filepath;
    bool modified;
};

/*==============================================================================
 * CORE FUNCTIONS
 *============================================================================*/

// Create/destroy
Config* config_create(void);
void config_destroy(Config *cfg);

// Load/save
bool config_load(Config *cfg, const char *filepath);
bool config_load_string(Config *cfg, const char *content);
bool config_save(Config *cfg, const char *filepath);
bool config_save_to_original(Config *cfg);
char* config_to_string(const Config *cfg);  // Caller must free

// Get values (returns default if not found)
const char* config_get_string(const Config *cfg, const char *section, const char *key, const char *default_value);
int config_get_int(const Config *cfg, const char *section, const char *key, int default_value);
long config_get_long(const Config *cfg, const char *section, const char *key, long default_value);
float config_get_float(const Config *cfg, const char *section, const char *key, float default_value);
double config_get_double(const Config *cfg, const char *section, const char *key, double default_value);
bool config_get_bool(const Config *cfg, const char *section, const char *key, bool default_value);

// Set values (creates section/key if not exists)
void config_set_string(Config *cfg, const char *section, const char *key, const char *value);
void config_set_int(Config *cfg, const char *section, const char *key, int value);
void config_set_long(Config *cfg, const char *section, const char *key, long value);
void config_set_float(Config *cfg, const char *section, const char *key, float value);
void config_set_double(Config *cfg, const char *section, const char *key, double value);
void config_set_bool(Config *cfg, const char *section, const char *key, bool value);

// Array values (comma-separated)
int config_get_int_array(const Config *cfg, const char *section, const char *key, int *out_array, int max_count);
int config_get_float_array(const Config *cfg, const char *section, const char *key, float *out_array, int max_count);
void config_set_int_array(Config *cfg, const char *section, const char *key, const int *array, int count);
void config_set_float_array(Config *cfg, const char *section, const char *key, const float *array, int count);

// Check existence
bool config_has_section(const Config *cfg, const char *section);
bool config_has_key(const Config *cfg, const char *section, const char *key);

// Remove
bool config_remove_key(Config *cfg, const char *section, const char *key);
bool config_remove_section(Config *cfg, const char *section);

// Comments
void config_set_section_comment(Config *cfg, const char *section, const char *comment);
void config_set_key_comment(Config *cfg, const char *section, const char *key, const char *comment);

// Clear all
void config_clear(Config *cfg);

/*==============================================================================
 * ITERATION
 *============================================================================*/

// Section iteration
typedef void (*ConfigSectionCallback)(const char *section_name, void *user_data);
void config_foreach_section(const Config *cfg, ConfigSectionCallback callback, void *user_data);

// Key iteration within a section
typedef void (*ConfigKeyCallback)(const char *key, const char *value, void *user_data);
void config_foreach_key(const Config *cfg, const char *section, ConfigKeyCallback callback, void *user_data);

// Get section/key counts
int config_section_count(const Config *cfg);
int config_key_count(const Config *cfg, const char *section);

// Get all section names (returns count, fills array)
int config_get_sections(const Config *cfg, const char **out_names, int max_count);

// Get all keys in a section (returns count, fills array)
int config_get_keys(const Config *cfg, const char *section, const char **out_keys, int max_count);

/*==============================================================================
 * UTILITY
 *============================================================================*/

// Merge another config into this one (overwrites existing keys)
void config_merge(Config *cfg, const Config *other);

// Create a copy of the config
Config* config_clone(const Config *cfg);

// Check if config has been modified since load
bool config_is_modified(const Config *cfg);

// Mark config as unmodified (e.g., after handling changes)
void config_clear_modified(Config *cfg);

#ifdef __cplusplus
}
#endif

/*==============================================================================
 * IMPLEMENTATION
 *============================================================================*/

#ifdef CONFIG_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <errno.h>

/*------------------------------------------------------------------------------
 * HELPER FUNCTIONS
 *----------------------------------------------------------------------------*/

static char* config_strdup(const char *str) {
    if (!str) return NULL;
    size_t len = strlen(str);
    char *copy = (char *)malloc(len + 1);
    if (copy) {
        memcpy(copy, str, len + 1);
    }
    return copy;
}

static void config_trim(char *str) {
    if (!str) return;

    // Trim leading
    char *start = str;
    while (*start && isspace((unsigned char)*start)) start++;

    // Trim trailing
    char *end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) end--;
    *(end + 1) = '\0';

    // Move if needed
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

static bool config_strcasecmp(const char *a, const char *b) {
    if (!a && !b) return true;
    if (!a || !b) return false;

    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return false;
        }
        a++;
        b++;
    }
    return *a == *b;
}

static ConfigSection* config_find_section(const Config *cfg, const char *name) {
    if (!cfg) return NULL;

    for (ConfigSection *s = cfg->sections; s; s = s->next) {
        if ((!name && !s->name) ||
            (name && s->name && config_strcasecmp(s->name, name))) {
            return s;
        }
    }
    return NULL;
}

static ConfigEntry* config_find_entry(ConfigSection *section, const char *key) {
    if (!section || !key) return NULL;

    for (ConfigEntry *e = section->entries; e; e = e->next) {
        if (e->key && config_strcasecmp(e->key, key)) {
            return e;
        }
    }
    return NULL;
}

static ConfigSection* config_create_section(Config *cfg, const char *name) {
    ConfigSection *section = (ConfigSection *)calloc(1, sizeof(ConfigSection));
    if (!section) return NULL;

    section->name = config_strdup(name);

    // Add to end of list
    if (!cfg->sections) {
        cfg->sections = section;
    } else {
        ConfigSection *last = cfg->sections;
        while (last->next) last = last->next;
        last->next = section;
    }

    cfg->modified = true;
    return section;
}

static ConfigEntry* config_create_entry(ConfigSection *section, const char *key, const char *value) {
    ConfigEntry *entry = (ConfigEntry *)calloc(1, sizeof(ConfigEntry));
    if (!entry) return NULL;

    entry->key = config_strdup(key);
    entry->value = config_strdup(value);

    // Add to end of list
    if (!section->entries) {
        section->entries = entry;
    } else {
        ConfigEntry *last = section->entries;
        while (last->next) last = last->next;
        last->next = entry;
    }

    return entry;
}

static void config_free_entry(ConfigEntry *entry) {
    if (!entry) return;
    free(entry->key);
    free(entry->value);
    free(entry->comment);
    free(entry);
}

static void config_free_section(ConfigSection *section) {
    if (!section) return;

    ConfigEntry *entry = section->entries;
    while (entry) {
        ConfigEntry *next = entry->next;
        config_free_entry(entry);
        entry = next;
    }

    free(section->name);
    free(section->comment);
    free(section);
}

/*------------------------------------------------------------------------------
 * CORE FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Config* config_create(void) {
    Config *cfg = (Config *)calloc(1, sizeof(Config));
    return cfg;
}

void config_destroy(Config *cfg) {
    if (!cfg) return;
    config_clear(cfg);
    free(cfg->filepath);
    free(cfg);
}

void config_clear(Config *cfg) {
    if (!cfg) return;

    ConfigSection *section = cfg->sections;
    while (section) {
        ConfigSection *next = section->next;
        config_free_section(section);
        section = next;
    }
    cfg->sections = NULL;
    cfg->modified = true;
}

bool config_load(Config *cfg, const char *filepath) {
    if (!cfg || !filepath) return false;

    FILE *file = fopen(filepath, "r");
    if (!file) return false;

    // Read entire file
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *content = (char *)malloc(size + 1);
    if (!content) {
        fclose(file);
        return false;
    }

    size_t read = fread(content, 1, size, file);
    content[read] = '\0';
    fclose(file);

    bool result = config_load_string(cfg, content);
    free(content);

    if (result) {
        free(cfg->filepath);
        cfg->filepath = config_strdup(filepath);
        cfg->modified = false;
    }

    return result;
}

bool config_load_string(Config *cfg, const char *content) {
    if (!cfg || !content) return false;

    config_clear(cfg);

    ConfigSection *current_section = NULL;
    char line[CONFIG_MAX_LINE_LENGTH];
    const char *ptr = content;

    while (*ptr) {
        // Read line
        size_t line_len = 0;
        while (*ptr && *ptr != '\n' && line_len < sizeof(line) - 1) {
            line[line_len++] = *ptr++;
        }
        line[line_len] = '\0';
        if (*ptr == '\n') ptr++;

        // Remove carriage return
        if (line_len > 0 && line[line_len - 1] == '\r') {
            line[--line_len] = '\0';
        }

        config_trim(line);

        // Skip empty lines and comments
        if (line[0] == '\0' || line[0] == '#' || line[0] == ';') {
            continue;
        }

        // Section header
        if (line[0] == '[') {
            char *end = strchr(line, ']');
            if (end) {
                *end = '\0';
                char *section_name = line + 1;
                config_trim(section_name);
                current_section = config_create_section(cfg, section_name);
            }
            continue;
        }

        // Key-value pair
        char *equals = strchr(line, '=');
        if (equals) {
            *equals = '\0';
            char *key = line;
            char *value = equals + 1;

            config_trim(key);
            config_trim(value);

            // Remove quotes from value if present
            size_t value_len = strlen(value);
            if (value_len >= 2 &&
                ((value[0] == '"' && value[value_len - 1] == '"') ||
                 (value[0] == '\'' && value[value_len - 1] == '\''))) {
                value[value_len - 1] = '\0';
                value++;
            }

            // Create global section if needed
            if (!current_section) {
                current_section = config_create_section(cfg, NULL);
            }

            if (current_section && key[0] != '\0') {
                config_create_entry(current_section, key, value);
            }
        }
    }

    cfg->modified = false;
    return true;
}

bool config_save(Config *cfg, const char *filepath) {
    if (!cfg || !filepath) return false;

    char *content = config_to_string(cfg);
    if (!content) return false;

    FILE *file = fopen(filepath, "w");
    if (!file) {
        free(content);
        return false;
    }

    size_t len = strlen(content);
    size_t written = fwrite(content, 1, len, file);
    fclose(file);
    free(content);

    if (written == len) {
        cfg->modified = false;
        return true;
    }
    return false;
}

bool config_save_to_original(Config *cfg) {
    if (!cfg || !cfg->filepath) return false;
    return config_save(cfg, cfg->filepath);
}

char* config_to_string(const Config *cfg) {
    if (!cfg) return NULL;

    // Estimate size
    size_t estimated_size = 256;
    for (ConfigSection *s = cfg->sections; s; s = s->next) {
        estimated_size += 128;  // Section header + comment
        for (ConfigEntry *e = s->entries; e; e = e->next) {
            estimated_size += CONFIG_MAX_LINE_LENGTH;
        }
    }

    char *result = (char *)malloc(estimated_size);
    if (!result) return NULL;

    char *ptr = result;
    *ptr = '\0';

    for (ConfigSection *s = cfg->sections; s; s = s->next) {
        // Section comment
        if (s->comment) {
            ptr += sprintf(ptr, "# %s\n", s->comment);
        }

        // Section header (skip for global section)
        if (s->name) {
            ptr += sprintf(ptr, "[%s]\n", s->name);
        }

        // Entries
        for (ConfigEntry *e = s->entries; e; e = e->next) {
            if (e->key) {
                if (e->comment) {
                    ptr += sprintf(ptr, "%s = %s  # %s\n",
                                   e->key, e->value ? e->value : "", e->comment);
                } else {
                    ptr += sprintf(ptr, "%s = %s\n",
                                   e->key, e->value ? e->value : "");
                }
            }
        }

        // Blank line between sections
        if (s->next) {
            *ptr++ = '\n';
            *ptr = '\0';
        }
    }

    return result;
}

/*------------------------------------------------------------------------------
 * GET/SET FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

const char* config_get_string(const Config *cfg, const char *section, const char *key, const char *default_value) {
    if (!cfg || !key) return default_value;

    ConfigSection *s = config_find_section(cfg, section);
    if (!s) return default_value;

    ConfigEntry *e = config_find_entry(s, key);
    if (!e || !e->value) return default_value;

    return e->value;
}

int config_get_int(const Config *cfg, const char *section, const char *key, int default_value) {
    const char *str = config_get_string(cfg, section, key, NULL);
    if (!str) return default_value;

    char *endptr;
    errno = 0;
    long val = strtol(str, &endptr, 10);
    if (errno != 0 || endptr == str) return default_value;
    return (int)val;
}

long config_get_long(const Config *cfg, const char *section, const char *key, long default_value) {
    const char *str = config_get_string(cfg, section, key, NULL);
    if (!str) return default_value;

    char *endptr;
    errno = 0;
    long val = strtol(str, &endptr, 10);
    if (errno != 0 || endptr == str) return default_value;
    return val;
}

float config_get_float(const Config *cfg, const char *section, const char *key, float default_value) {
    const char *str = config_get_string(cfg, section, key, NULL);
    if (!str) return default_value;

    char *endptr;
    errno = 0;
    float val = strtof(str, &endptr);
    if (errno != 0 || endptr == str) return default_value;
    return val;
}

double config_get_double(const Config *cfg, const char *section, const char *key, double default_value) {
    const char *str = config_get_string(cfg, section, key, NULL);
    if (!str) return default_value;

    char *endptr;
    errno = 0;
    double val = strtod(str, &endptr);
    if (errno != 0 || endptr == str) return default_value;
    return val;
}

bool config_get_bool(const Config *cfg, const char *section, const char *key, bool default_value) {
    const char *str = config_get_string(cfg, section, key, NULL);
    if (!str) return default_value;

    if (config_strcasecmp(str, "true") || config_strcasecmp(str, "yes") ||
        config_strcasecmp(str, "1") || config_strcasecmp(str, "on")) {
        return true;
    }
    if (config_strcasecmp(str, "false") || config_strcasecmp(str, "no") ||
        config_strcasecmp(str, "0") || config_strcasecmp(str, "off")) {
        return false;
    }
    return default_value;
}

void config_set_string(Config *cfg, const char *section, const char *key, const char *value) {
    if (!cfg || !key) return;

    ConfigSection *s = config_find_section(cfg, section);
    if (!s) {
        s = config_create_section(cfg, section);
        if (!s) return;
    }

    ConfigEntry *e = config_find_entry(s, key);
    if (e) {
        free(e->value);
        e->value = config_strdup(value);
    } else {
        config_create_entry(s, key, value);
    }

    cfg->modified = true;
}

void config_set_int(Config *cfg, const char *section, const char *key, int value) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%d", value);
    config_set_string(cfg, section, key, buf);
}

void config_set_long(Config *cfg, const char *section, const char *key, long value) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%ld", value);
    config_set_string(cfg, section, key, buf);
}

void config_set_float(Config *cfg, const char *section, const char *key, float value) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%g", value);
    config_set_string(cfg, section, key, buf);
}

void config_set_double(Config *cfg, const char *section, const char *key, double value) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%g", value);
    config_set_string(cfg, section, key, buf);
}

void config_set_bool(Config *cfg, const char *section, const char *key, bool value) {
    config_set_string(cfg, section, key, value ? "true" : "false");
}

/*------------------------------------------------------------------------------
 * ARRAY FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

int config_get_int_array(const Config *cfg, const char *section, const char *key, int *out_array, int max_count) {
    const char *str = config_get_string(cfg, section, key, NULL);
    if (!str || !out_array || max_count <= 0) return 0;

    int count = 0;
    const char *ptr = str;

    while (*ptr && count < max_count) {
        // Skip whitespace and commas
        while (*ptr && (isspace((unsigned char)*ptr) || *ptr == ',')) ptr++;
        if (!*ptr) break;

        // Parse number
        char *endptr;
        long val = strtol(ptr, &endptr, 10);
        if (endptr == ptr) break;

        out_array[count++] = (int)val;
        ptr = endptr;
    }

    return count;
}

int config_get_float_array(const Config *cfg, const char *section, const char *key, float *out_array, int max_count) {
    const char *str = config_get_string(cfg, section, key, NULL);
    if (!str || !out_array || max_count <= 0) return 0;

    int count = 0;
    const char *ptr = str;

    while (*ptr && count < max_count) {
        while (*ptr && (isspace((unsigned char)*ptr) || *ptr == ',')) ptr++;
        if (!*ptr) break;

        char *endptr;
        float val = strtof(ptr, &endptr);
        if (endptr == ptr) break;

        out_array[count++] = val;
        ptr = endptr;
    }

    return count;
}

void config_set_int_array(Config *cfg, const char *section, const char *key, const int *array, int count) {
    if (!cfg || !key || !array || count <= 0) return;

    char buf[CONFIG_MAX_VALUE_LENGTH];
    char *ptr = buf;
    size_t remaining = sizeof(buf);

    for (int i = 0; i < count && remaining > 10; i++) {
        int written;
        if (i == 0) {
            written = snprintf(ptr, remaining, "%d", array[i]);
        } else {
            written = snprintf(ptr, remaining, ", %d", array[i]);
        }
        if (written > 0 && (size_t)written < remaining) {
            ptr += written;
            remaining -= written;
        }
    }

    config_set_string(cfg, section, key, buf);
}

void config_set_float_array(Config *cfg, const char *section, const char *key, const float *array, int count) {
    if (!cfg || !key || !array || count <= 0) return;

    char buf[CONFIG_MAX_VALUE_LENGTH];
    char *ptr = buf;
    size_t remaining = sizeof(buf);

    for (int i = 0; i < count && remaining > 20; i++) {
        int written;
        if (i == 0) {
            written = snprintf(ptr, remaining, "%g", array[i]);
        } else {
            written = snprintf(ptr, remaining, ", %g", array[i]);
        }
        if (written > 0 && (size_t)written < remaining) {
            ptr += written;
            remaining -= written;
        }
    }

    config_set_string(cfg, section, key, buf);
}

/*------------------------------------------------------------------------------
 * QUERY FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

bool config_has_section(const Config *cfg, const char *section) {
    return config_find_section(cfg, section) != NULL;
}

bool config_has_key(const Config *cfg, const char *section, const char *key) {
    ConfigSection *s = config_find_section(cfg, section);
    if (!s) return false;
    return config_find_entry(s, key) != NULL;
}

bool config_remove_key(Config *cfg, const char *section, const char *key) {
    if (!cfg || !key) return false;

    ConfigSection *s = config_find_section(cfg, section);
    if (!s) return false;

    ConfigEntry *prev = NULL;
    for (ConfigEntry *e = s->entries; e; prev = e, e = e->next) {
        if (e->key && config_strcasecmp(e->key, key)) {
            if (prev) {
                prev->next = e->next;
            } else {
                s->entries = e->next;
            }
            config_free_entry(e);
            cfg->modified = true;
            return true;
        }
    }
    return false;
}

bool config_remove_section(Config *cfg, const char *section) {
    if (!cfg) return false;

    ConfigSection *prev = NULL;
    for (ConfigSection *s = cfg->sections; s; prev = s, s = s->next) {
        if ((!section && !s->name) ||
            (section && s->name && config_strcasecmp(s->name, section))) {
            if (prev) {
                prev->next = s->next;
            } else {
                cfg->sections = s->next;
            }
            config_free_section(s);
            cfg->modified = true;
            return true;
        }
    }
    return false;
}

void config_set_section_comment(Config *cfg, const char *section, const char *comment) {
    if (!cfg) return;

    ConfigSection *s = config_find_section(cfg, section);
    if (!s) {
        s = config_create_section(cfg, section);
        if (!s) return;
    }

    free(s->comment);
    s->comment = config_strdup(comment);
    cfg->modified = true;
}

void config_set_key_comment(Config *cfg, const char *section, const char *key, const char *comment) {
    if (!cfg || !key) return;

    ConfigSection *s = config_find_section(cfg, section);
    if (!s) return;

    ConfigEntry *e = config_find_entry(s, key);
    if (!e) return;

    free(e->comment);
    e->comment = config_strdup(comment);
    cfg->modified = true;
}

/*------------------------------------------------------------------------------
 * ITERATION FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

void config_foreach_section(const Config *cfg, ConfigSectionCallback callback, void *user_data) {
    if (!cfg || !callback) return;

    for (ConfigSection *s = cfg->sections; s; s = s->next) {
        callback(s->name, user_data);
    }
}

void config_foreach_key(const Config *cfg, const char *section, ConfigKeyCallback callback, void *user_data) {
    if (!cfg || !callback) return;

    ConfigSection *s = config_find_section(cfg, section);
    if (!s) return;

    for (ConfigEntry *e = s->entries; e; e = e->next) {
        if (e->key) {
            callback(e->key, e->value, user_data);
        }
    }
}

int config_section_count(const Config *cfg) {
    if (!cfg) return 0;

    int count = 0;
    for (ConfigSection *s = cfg->sections; s; s = s->next) {
        count++;
    }
    return count;
}

int config_key_count(const Config *cfg, const char *section) {
    ConfigSection *s = config_find_section(cfg, section);
    if (!s) return 0;

    int count = 0;
    for (ConfigEntry *e = s->entries; e; e = e->next) {
        if (e->key) count++;
    }
    return count;
}

int config_get_sections(const Config *cfg, const char **out_names, int max_count) {
    if (!cfg || !out_names || max_count <= 0) return 0;

    int count = 0;
    for (ConfigSection *s = cfg->sections; s && count < max_count; s = s->next) {
        out_names[count++] = s->name;
    }
    return count;
}

int config_get_keys(const Config *cfg, const char *section, const char **out_keys, int max_count) {
    if (!cfg || !out_keys || max_count <= 0) return 0;

    ConfigSection *s = config_find_section(cfg, section);
    if (!s) return 0;

    int count = 0;
    for (ConfigEntry *e = s->entries; e && count < max_count; e = e->next) {
        if (e->key) {
            out_keys[count++] = e->key;
        }
    }
    return count;
}

/*------------------------------------------------------------------------------
 * UTILITY FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

void config_merge(Config *cfg, const Config *other) {
    if (!cfg || !other) return;

    for (ConfigSection *s = other->sections; s; s = s->next) {
        for (ConfigEntry *e = s->entries; e; e = e->next) {
            if (e->key) {
                config_set_string(cfg, s->name, e->key, e->value);
            }
        }
    }
}

Config* config_clone(const Config *cfg) {
    if (!cfg) return NULL;

    Config *clone = config_create();
    if (!clone) return NULL;

    config_merge(clone, cfg);

    if (cfg->filepath) {
        clone->filepath = config_strdup(cfg->filepath);
    }

    clone->modified = cfg->modified;
    return clone;
}

bool config_is_modified(const Config *cfg) {
    return cfg ? cfg->modified : false;
}

void config_clear_modified(Config *cfg) {
    if (cfg) cfg->modified = false;
}

#endif // CONFIG_IMPLEMENTATION

#endif // CONFIG_H
