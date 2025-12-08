/*
 * logger.h - Logging Utilities
 *
 * A flexible logging system with multiple log levels, file output,
 * and colored console output.
 *
 * USAGE:
 *   #define LOGGER_IMPLEMENTATION
 *   #include "logger.h"
 *
 *   // Simple usage
 *   LOG_INFO("Application started");
 *   LOG_DEBUG("Value: %d", value);
 *   LOG_ERROR("Failed to open file: %s", filename);
 *
 *   // Advanced usage
 *   Logger *logger = logger_create("app.log", LOG_LEVEL_DEBUG);
 *   logger_info(logger, "Custom logger message");
 *   logger_destroy(logger);
 *
 * LICENSE: MIT (same as raylib)
 */

#ifndef LOGGER_H
#define LOGGER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 * CONFIGURATION
 *============================================================================*/

#ifndef LOG_MAX_MESSAGE_LENGTH
    #define LOG_MAX_MESSAGE_LENGTH 4096
#endif

#ifndef LOG_MAX_CALLBACKS
    #define LOG_MAX_CALLBACKS 8
#endif

// Disable colors for platforms that don't support ANSI codes
#ifndef LOG_USE_COLORS
    #if defined(_WIN32) && !defined(__MINGW32__)
        #define LOG_USE_COLORS 0
    #else
        #define LOG_USE_COLORS 1
    #endif
#endif

/*==============================================================================
 * TYPE DEFINITIONS
 *============================================================================*/

// Log levels
typedef enum LogLevel {
    LOG_LEVEL_TRACE = 0,
    LOG_LEVEL_DEBUG = 1,
    LOG_LEVEL_INFO = 2,
    LOG_LEVEL_WARN = 3,
    LOG_LEVEL_ERROR = 4,
    LOG_LEVEL_FATAL = 5,
    LOG_LEVEL_NONE = 6     // Disable all logging
} LogLevel;

// Log entry structure passed to callbacks
typedef struct LogEntry {
    LogLevel level;
    const char *file;
    int line;
    const char *function;
    const char *message;
    double timestamp;       // Seconds since logger init
} LogEntry;

// Callback function type
typedef void (*LogCallback)(const LogEntry *entry, void *user_data);

// Logger instance
typedef struct Logger {
    LogLevel min_level;
    bool show_timestamp;
    bool show_level;
    bool show_location;
    bool use_colors;
    bool quiet;             // Suppress console output
    void *file;             // FILE* handle (if logging to file)
    LogCallback callbacks[LOG_MAX_CALLBACKS];
    void *callback_user_data[LOG_MAX_CALLBACKS];
    int callback_count;
    double start_time;
} Logger;

/*==============================================================================
 * GLOBAL LOGGER FUNCTIONS
 *============================================================================*/

// Initialize/shutdown the global logger
void log_init(void);
void log_shutdown(void);

// Configure the global logger
void log_set_level(LogLevel level);
void log_set_file(const char *filepath);
void log_set_quiet(bool quiet);
void log_set_colors(bool colors);
void log_set_timestamp(bool show);
void log_set_location(bool show);

// Add/remove callbacks for the global logger
void log_add_callback(LogCallback callback, void *user_data);
void log_remove_callback(LogCallback callback);

// Get current log level
LogLevel log_get_level(void);

// Check if a level would be logged
bool log_is_enabled(LogLevel level);

// Core logging functions (use macros instead for file/line info)
void log_write(LogLevel level, const char *file, int line, const char *func, const char *fmt, ...);
void log_write_v(LogLevel level, const char *file, int line, const char *func, const char *fmt, va_list args);

/*==============================================================================
 * LOGGING MACROS (Global Logger)
 *============================================================================*/

#define LOG_TRACE(...) log_write(LOG_LEVEL_TRACE, __FILE__, __LINE__, __func__, __VA_ARGS__)
#define LOG_DEBUG(...) log_write(LOG_LEVEL_DEBUG, __FILE__, __LINE__, __func__, __VA_ARGS__)
#define LOG_INFO(...)  log_write(LOG_LEVEL_INFO,  __FILE__, __LINE__, __func__, __VA_ARGS__)
#define LOG_WARN(...)  log_write(LOG_LEVEL_WARN,  __FILE__, __LINE__, __func__, __VA_ARGS__)
#define LOG_ERROR(...) log_write(LOG_LEVEL_ERROR, __FILE__, __LINE__, __func__, __VA_ARGS__)
#define LOG_FATAL(...) log_write(LOG_LEVEL_FATAL, __FILE__, __LINE__, __func__, __VA_ARGS__)

// Conditional logging
#define LOG_IF(cond, level, ...) \
    do { if (cond) log_write(level, __FILE__, __LINE__, __func__, __VA_ARGS__); } while(0)

// Assertion with logging
#define LOG_ASSERT(cond, ...) \
    do { \
        if (!(cond)) { \
            LOG_FATAL("Assertion failed: " #cond); \
            LOG_FATAL(__VA_ARGS__); \
        } \
    } while(0)

/*==============================================================================
 * INSTANCE LOGGER FUNCTIONS
 *============================================================================*/

// Create/destroy logger instances
Logger* logger_create(const char *filepath, LogLevel min_level);
void logger_destroy(Logger *logger);

// Configure instance
void logger_set_level(Logger *logger, LogLevel level);
void logger_set_quiet(Logger *logger, bool quiet);
void logger_set_colors(Logger *logger, bool colors);
void logger_set_timestamp(Logger *logger, bool show);
void logger_set_location(Logger *logger, bool show);

// Add/remove callbacks
void logger_add_callback(Logger *logger, LogCallback callback, void *user_data);
void logger_remove_callback(Logger *logger, LogCallback callback);

// Instance logging functions
void logger_trace(Logger *logger, const char *fmt, ...);
void logger_debug(Logger *logger, const char *fmt, ...);
void logger_info(Logger *logger, const char *fmt, ...);
void logger_warn(Logger *logger, const char *fmt, ...);
void logger_error(Logger *logger, const char *fmt, ...);
void logger_fatal(Logger *logger, const char *fmt, ...);

// Generic logging function
void logger_log(Logger *logger, LogLevel level, const char *file, int line,
                const char *func, const char *fmt, ...);
void logger_log_v(Logger *logger, LogLevel level, const char *file, int line,
                  const char *func, const char *fmt, va_list args);

/*==============================================================================
 * UTILITY FUNCTIONS
 *============================================================================*/

// Get string representation of log level
const char* log_level_string(LogLevel level);

// Get colored string representation (ANSI escape codes)
const char* log_level_color(LogLevel level);

// Reset color
const char* log_color_reset(void);

// Parse log level from string ("debug", "info", etc.)
LogLevel log_level_from_string(const char *str);

// Get current timestamp in seconds
double log_get_time(void);

// Format timestamp as string
void log_format_time(char *buffer, size_t size, double timestamp);

/*==============================================================================
 * SPECIALIZED LOGGERS
 *============================================================================*/

// Hex dump (for debugging binary data)
void log_hex_dump(LogLevel level, const void *data, size_t size, const char *label);

// Memory allocation tracking helpers
void log_memory_alloc(const char *file, int line, void *ptr, size_t size);
void log_memory_free(const char *file, int line, void *ptr);

#ifdef __cplusplus
}
#endif

/*==============================================================================
 * IMPLEMENTATION
 *============================================================================*/

#ifdef LOGGER_IMPLEMENTATION

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#if defined(_WIN32)
    #include <windows.h>
#else
    #include <sys/time.h>
#endif

/*------------------------------------------------------------------------------
 * GLOBAL STATE
 *----------------------------------------------------------------------------*/

static Logger g_logger = {
    .min_level = LOG_LEVEL_INFO,
    .show_timestamp = true,
    .show_level = true,
    .show_location = false,
    .use_colors = LOG_USE_COLORS,
    .quiet = false,
    .file = NULL,
    .callback_count = 0,
    .start_time = 0.0
};

static bool g_initialized = false;

/*------------------------------------------------------------------------------
 * TIME FUNCTIONS
 *----------------------------------------------------------------------------*/

double log_get_time(void) {
#if defined(_WIN32)
    static LARGE_INTEGER freq = {0};
    static LARGE_INTEGER start = {0};

    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&start);
    }

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (double)(now.QuadPart - start.QuadPart) / (double)freq.QuadPart;
#else
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec / 1000000.0;
#endif
}

void log_format_time(char *buffer, size_t size, double timestamp) {
    time_t t = (time_t)timestamp;
    struct tm *tm_info = localtime(&t);

    double frac = timestamp - (double)t;
    int ms = (int)(frac * 1000.0);

    strftime(buffer, size - 5, "%H:%M:%S", tm_info);
    size_t len = strlen(buffer);
    snprintf(buffer + len, size - len, ".%03d", ms);
}

/*------------------------------------------------------------------------------
 * STRING HELPERS
 *----------------------------------------------------------------------------*/

static const char *level_strings[] = {
    "TRACE", "DEBUG", "INFO", "WARN", "ERROR", "FATAL", "NONE"
};

static const char *level_colors[] = {
    "\x1b[94m",    // TRACE - bright blue
    "\x1b[36m",    // DEBUG - cyan
    "\x1b[32m",    // INFO  - green
    "\x1b[33m",    // WARN  - yellow
    "\x1b[31m",    // ERROR - red
    "\x1b[35m",    // FATAL - magenta
    ""             // NONE
};

const char* log_level_string(LogLevel level) {
    if (level >= 0 && level <= LOG_LEVEL_NONE) {
        return level_strings[level];
    }
    return "UNKNOWN";
}

const char* log_level_color(LogLevel level) {
    if (level >= 0 && level < LOG_LEVEL_NONE) {
        return level_colors[level];
    }
    return "";
}

const char* log_color_reset(void) {
    return "\x1b[0m";
}

LogLevel log_level_from_string(const char *str) {
    if (!str) return LOG_LEVEL_INFO;

    if (strcasecmp(str, "trace") == 0) return LOG_LEVEL_TRACE;
    if (strcasecmp(str, "debug") == 0) return LOG_LEVEL_DEBUG;
    if (strcasecmp(str, "info") == 0) return LOG_LEVEL_INFO;
    if (strcasecmp(str, "warn") == 0 || strcasecmp(str, "warning") == 0) return LOG_LEVEL_WARN;
    if (strcasecmp(str, "error") == 0) return LOG_LEVEL_ERROR;
    if (strcasecmp(str, "fatal") == 0) return LOG_LEVEL_FATAL;
    if (strcasecmp(str, "none") == 0 || strcasecmp(str, "off") == 0) return LOG_LEVEL_NONE;

    return LOG_LEVEL_INFO;
}

/*------------------------------------------------------------------------------
 * CORE LOGGING IMPLEMENTATION
 *----------------------------------------------------------------------------*/

static void logger_output(Logger *logger, const LogEntry *entry) {
    if (!logger) return;

    char time_buf[32] = "";
    if (logger->show_timestamp) {
        log_format_time(time_buf, sizeof(time_buf), entry->timestamp);
    }

    // Get file basename
    const char *file_basename = entry->file;
    if (file_basename) {
        const char *slash = strrchr(file_basename, '/');
        const char *backslash = strrchr(file_basename, '\\');
        if (backslash > slash) slash = backslash;
        if (slash) file_basename = slash + 1;
    }

    // Console output
    if (!logger->quiet) {
        FILE *stream = (entry->level >= LOG_LEVEL_ERROR) ? stderr : stdout;

        if (logger->use_colors) {
            fprintf(stream, "%s", log_level_color(entry->level));
        }

        if (logger->show_timestamp) {
            fprintf(stream, "[%s] ", time_buf);
        }

        if (logger->show_level) {
            fprintf(stream, "%-5s ", log_level_string(entry->level));
        }

        if (logger->show_location && entry->file) {
            fprintf(stream, "%s:%d ", file_basename, entry->line);
        }

        fprintf(stream, "%s", entry->message);

        if (logger->use_colors) {
            fprintf(stream, "%s", log_color_reset());
        }

        fprintf(stream, "\n");
        fflush(stream);
    }

    // File output
    if (logger->file) {
        FILE *f = (FILE *)logger->file;

        if (logger->show_timestamp) {
            fprintf(f, "[%s] ", time_buf);
        }

        if (logger->show_level) {
            fprintf(f, "%-5s ", log_level_string(entry->level));
        }

        if (logger->show_location && entry->file) {
            fprintf(f, "%s:%d ", file_basename, entry->line);
        }

        fprintf(f, "%s\n", entry->message);
        fflush(f);
    }

    // Callbacks
    for (int i = 0; i < logger->callback_count; i++) {
        if (logger->callbacks[i]) {
            logger->callbacks[i](entry, logger->callback_user_data[i]);
        }
    }
}

void logger_log_v(Logger *logger, LogLevel level, const char *file, int line,
                  const char *func, const char *fmt, va_list args) {
    if (!logger || level < logger->min_level) return;

    char message[LOG_MAX_MESSAGE_LENGTH];
    vsnprintf(message, sizeof(message), fmt, args);

    LogEntry entry = {
        .level = level,
        .file = file,
        .line = line,
        .function = func,
        .message = message,
        .timestamp = log_get_time() - logger->start_time
    };

    logger_output(logger, &entry);
}

void logger_log(Logger *logger, LogLevel level, const char *file, int line,
                const char *func, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    logger_log_v(logger, level, file, line, func, fmt, args);
    va_end(args);
}

/*------------------------------------------------------------------------------
 * GLOBAL LOGGER IMPLEMENTATION
 *----------------------------------------------------------------------------*/

void log_init(void) {
    if (g_initialized) return;

    g_logger.start_time = log_get_time();
    g_initialized = true;
}

void log_shutdown(void) {
    if (!g_initialized) return;

    if (g_logger.file) {
        fclose((FILE *)g_logger.file);
        g_logger.file = NULL;
    }

    g_logger.callback_count = 0;
    g_initialized = false;
}

void log_set_level(LogLevel level) {
    g_logger.min_level = level;
}

void log_set_file(const char *filepath) {
    if (g_logger.file) {
        fclose((FILE *)g_logger.file);
        g_logger.file = NULL;
    }

    if (filepath) {
        g_logger.file = fopen(filepath, "a");
    }
}

void log_set_quiet(bool quiet) {
    g_logger.quiet = quiet;
}

void log_set_colors(bool colors) {
    g_logger.use_colors = colors;
}

void log_set_timestamp(bool show) {
    g_logger.show_timestamp = show;
}

void log_set_location(bool show) {
    g_logger.show_location = show;
}

void log_add_callback(LogCallback callback, void *user_data) {
    if (g_logger.callback_count >= LOG_MAX_CALLBACKS) return;

    g_logger.callbacks[g_logger.callback_count] = callback;
    g_logger.callback_user_data[g_logger.callback_count] = user_data;
    g_logger.callback_count++;
}

void log_remove_callback(LogCallback callback) {
    for (int i = 0; i < g_logger.callback_count; i++) {
        if (g_logger.callbacks[i] == callback) {
            // Shift remaining callbacks
            for (int j = i; j < g_logger.callback_count - 1; j++) {
                g_logger.callbacks[j] = g_logger.callbacks[j + 1];
                g_logger.callback_user_data[j] = g_logger.callback_user_data[j + 1];
            }
            g_logger.callback_count--;
            return;
        }
    }
}

LogLevel log_get_level(void) {
    return g_logger.min_level;
}

bool log_is_enabled(LogLevel level) {
    return level >= g_logger.min_level;
}

void log_write(LogLevel level, const char *file, int line, const char *func, const char *fmt, ...) {
    if (!g_initialized) {
        log_init();
    }

    va_list args;
    va_start(args, fmt);
    logger_log_v(&g_logger, level, file, line, func, fmt, args);
    va_end(args);
}

void log_write_v(LogLevel level, const char *file, int line, const char *func, const char *fmt, va_list args) {
    if (!g_initialized) {
        log_init();
    }

    logger_log_v(&g_logger, level, file, line, func, fmt, args);
}

/*------------------------------------------------------------------------------
 * INSTANCE LOGGER IMPLEMENTATION
 *----------------------------------------------------------------------------*/

Logger* logger_create(const char *filepath, LogLevel min_level) {
    Logger *logger = (Logger *)calloc(1, sizeof(Logger));
    if (!logger) return NULL;

    logger->min_level = min_level;
    logger->show_timestamp = true;
    logger->show_level = true;
    logger->show_location = false;
    logger->use_colors = LOG_USE_COLORS;
    logger->quiet = false;
    logger->start_time = log_get_time();

    if (filepath) {
        logger->file = fopen(filepath, "a");
    }

    return logger;
}

void logger_destroy(Logger *logger) {
    if (!logger) return;

    if (logger->file) {
        fclose((FILE *)logger->file);
    }

    free(logger);
}

void logger_set_level(Logger *logger, LogLevel level) {
    if (logger) logger->min_level = level;
}

void logger_set_quiet(Logger *logger, bool quiet) {
    if (logger) logger->quiet = quiet;
}

void logger_set_colors(Logger *logger, bool colors) {
    if (logger) logger->use_colors = colors;
}

void logger_set_timestamp(Logger *logger, bool show) {
    if (logger) logger->show_timestamp = show;
}

void logger_set_location(Logger *logger, bool show) {
    if (logger) logger->show_location = show;
}

void logger_add_callback(Logger *logger, LogCallback callback, void *user_data) {
    if (!logger || logger->callback_count >= LOG_MAX_CALLBACKS) return;

    logger->callbacks[logger->callback_count] = callback;
    logger->callback_user_data[logger->callback_count] = user_data;
    logger->callback_count++;
}

void logger_remove_callback(Logger *logger, LogCallback callback) {
    if (!logger) return;

    for (int i = 0; i < logger->callback_count; i++) {
        if (logger->callbacks[i] == callback) {
            for (int j = i; j < logger->callback_count - 1; j++) {
                logger->callbacks[j] = logger->callbacks[j + 1];
                logger->callback_user_data[j] = logger->callback_user_data[j + 1];
            }
            logger->callback_count--;
            return;
        }
    }
}

void logger_trace(Logger *logger, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    logger_log_v(logger, LOG_LEVEL_TRACE, NULL, 0, NULL, fmt, args);
    va_end(args);
}

void logger_debug(Logger *logger, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    logger_log_v(logger, LOG_LEVEL_DEBUG, NULL, 0, NULL, fmt, args);
    va_end(args);
}

void logger_info(Logger *logger, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    logger_log_v(logger, LOG_LEVEL_INFO, NULL, 0, NULL, fmt, args);
    va_end(args);
}

void logger_warn(Logger *logger, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    logger_log_v(logger, LOG_LEVEL_WARN, NULL, 0, NULL, fmt, args);
    va_end(args);
}

void logger_error(Logger *logger, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    logger_log_v(logger, LOG_LEVEL_ERROR, NULL, 0, NULL, fmt, args);
    va_end(args);
}

void logger_fatal(Logger *logger, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    logger_log_v(logger, LOG_LEVEL_FATAL, NULL, 0, NULL, fmt, args);
    va_end(args);
}

/*------------------------------------------------------------------------------
 * SPECIALIZED LOGGING IMPLEMENTATION
 *----------------------------------------------------------------------------*/

void log_hex_dump(LogLevel level, const void *data, size_t size, const char *label) {
    if (!log_is_enabled(level)) return;

    const unsigned char *bytes = (const unsigned char *)data;

    if (label) {
        log_write(level, __FILE__, __LINE__, __func__, "Hex dump: %s (%zu bytes)", label, size);
    }

    char line[80];
    char ascii[17];
    ascii[16] = '\0';

    for (size_t i = 0; i < size; i++) {
        size_t offset = i % 16;

        if (offset == 0) {
            snprintf(line, sizeof(line), "%08zx  ", i);
        }

        char hex[4];
        snprintf(hex, sizeof(hex), "%02x ", bytes[i]);
        strcat(line, hex);

        ascii[offset] = (bytes[i] >= 32 && bytes[i] < 127) ? bytes[i] : '.';

        if (offset == 7) {
            strcat(line, " ");
        }

        if (offset == 15 || i == size - 1) {
            // Pad incomplete lines
            for (size_t j = offset + 1; j < 16; j++) {
                strcat(line, "   ");
                if (j == 7) strcat(line, " ");
                ascii[j] = ' ';
            }
            ascii[offset + 1] = '\0';

            strcat(line, " |");
            strcat(line, ascii);
            strcat(line, "|");

            log_write(level, NULL, 0, NULL, "%s", line);
        }
    }
}

void log_memory_alloc(const char *file, int line, void *ptr, size_t size) {
    log_write(LOG_LEVEL_TRACE, file, line, NULL, "ALLOC: %p (%zu bytes)", ptr, size);
}

void log_memory_free(const char *file, int line, void *ptr) {
    log_write(LOG_LEVEL_TRACE, file, line, NULL, "FREE:  %p", ptr);
}

#endif // LOGGER_IMPLEMENTATION

#endif // LOGGER_H
