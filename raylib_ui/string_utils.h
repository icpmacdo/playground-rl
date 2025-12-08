/*
 * string_utils.h - String Manipulation Utilities
 *
 * A collection of safe and convenient string manipulation functions for C.
 * All functions are designed to be buffer-overflow safe.
 *
 * USAGE:
 *   #define STRING_UTILS_IMPLEMENTATION
 *   #include "string_utils.h"
 *
 * LICENSE: MIT (same as raylib)
 */

#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <stddef.h>
#include <stdbool.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 * CONFIGURATION
 *============================================================================*/

#ifndef STR_MAX_FORMAT_LENGTH
    #define STR_MAX_FORMAT_LENGTH 4096
#endif

/*==============================================================================
 * STRING BUILDER - Dynamic string construction
 *============================================================================*/

typedef struct StringBuilder {
    char *data;
    size_t length;
    size_t capacity;
} StringBuilder;

// Create/destroy
StringBuilder sb_create(size_t initial_capacity);
StringBuilder sb_from_string(const char *str);
void sb_destroy(StringBuilder *sb);

// Get result (caller must free if owns_memory is true)
char* sb_to_string(const StringBuilder *sb);
const char* sb_get(const StringBuilder *sb);

// Modification
void sb_clear(StringBuilder *sb);
void sb_append(StringBuilder *sb, const char *str);
void sb_append_n(StringBuilder *sb, const char *str, size_t n);
void sb_append_char(StringBuilder *sb, char c);
void sb_append_int(StringBuilder *sb, int value);
void sb_append_float(StringBuilder *sb, float value, int precision);
void sb_append_format(StringBuilder *sb, const char *format, ...);
void sb_append_vformat(StringBuilder *sb, const char *format, va_list args);
void sb_prepend(StringBuilder *sb, const char *str);
void sb_insert(StringBuilder *sb, size_t index, const char *str);
void sb_remove(StringBuilder *sb, size_t start, size_t length);
void sb_replace(StringBuilder *sb, const char *old_str, const char *new_str);
void sb_replace_all(StringBuilder *sb, const char *old_str, const char *new_str);

// Utility
void sb_trim(StringBuilder *sb);
void sb_trim_left(StringBuilder *sb);
void sb_trim_right(StringBuilder *sb);
void sb_to_upper(StringBuilder *sb);
void sb_to_lower(StringBuilder *sb);
void sb_reverse(StringBuilder *sb);
void sb_shrink_to_fit(StringBuilder *sb);

/*==============================================================================
 * STATIC STRING FUNCTIONS - Work with fixed buffers
 *============================================================================*/

// Safe string copy (always null-terminates)
size_t str_copy(char *dest, size_t dest_size, const char *src);

// Safe string concatenation
size_t str_concat(char *dest, size_t dest_size, const char *src);

// Safe formatted string
size_t str_format(char *dest, size_t dest_size, const char *format, ...);
size_t str_vformat(char *dest, size_t dest_size, const char *format, va_list args);

// String length (with max limit for safety)
size_t str_length(const char *str);
size_t str_length_max(const char *str, size_t max_len);

// Comparison
int str_compare(const char *a, const char *b);
int str_compare_nocase(const char *a, const char *b);
int str_compare_n(const char *a, const char *b, size_t n);
bool str_equals(const char *a, const char *b);
bool str_equals_nocase(const char *a, const char *b);
bool str_starts_with(const char *str, const char *prefix);
bool str_ends_with(const char *str, const char *suffix);
bool str_contains(const char *str, const char *substr);

// Search
const char* str_find(const char *str, const char *substr);
const char* str_find_last(const char *str, const char *substr);
const char* str_find_char(const char *str, char c);
const char* str_find_char_last(const char *str, char c);
size_t str_index_of(const char *str, const char *substr);
size_t str_index_of_char(const char *str, char c);

// Transformation (modifies buffer in place)
void str_to_upper(char *str);
void str_to_lower(char *str);
void str_reverse(char *str);
void str_trim(char *str);
void str_trim_left(char *str);
void str_trim_right(char *str);

// Transformation (writes to output buffer)
size_t str_substring(char *dest, size_t dest_size, const char *src, size_t start, size_t length);
size_t str_replace(char *dest, size_t dest_size, const char *src, const char *old_str, const char *new_str);
size_t str_replace_all(char *dest, size_t dest_size, const char *src, const char *old_str, const char *new_str);

// Character classification
bool str_is_digit(char c);
bool str_is_alpha(char c);
bool str_is_alnum(char c);
bool str_is_space(char c);
bool str_is_upper(char c);
bool str_is_lower(char c);
bool str_is_printable(char c);

// String validation
bool str_is_numeric(const char *str);
bool str_is_integer(const char *str);
bool str_is_float(const char *str);
bool str_is_empty(const char *str);
bool str_is_blank(const char *str);  // Empty or only whitespace

// Conversion
int str_to_int(const char *str, int default_value);
long str_to_long(const char *str, long default_value);
float str_to_float(const char *str, float default_value);
double str_to_double(const char *str, double default_value);
bool str_to_bool(const char *str, bool default_value);

// Integer/float to string
size_t int_to_str(char *dest, size_t dest_size, int value);
size_t long_to_str(char *dest, size_t dest_size, long value);
size_t float_to_str(char *dest, size_t dest_size, float value, int precision);

/*==============================================================================
 * STRING ARRAY / SPLIT FUNCTIONS
 *============================================================================*/

typedef struct StringArray {
    char **strings;
    size_t count;
    size_t capacity;
} StringArray;

// Create/destroy
StringArray str_array_create(size_t initial_capacity);
void str_array_destroy(StringArray *arr);

// Modification
void str_array_push(StringArray *arr, const char *str);
void str_array_pop(StringArray *arr);
void str_array_clear(StringArray *arr);
void str_array_remove(StringArray *arr, size_t index);

// Access
const char* str_array_get(const StringArray *arr, size_t index);

// Split/Join
StringArray str_split(const char *str, const char *delimiter);
StringArray str_split_lines(const char *str);
char* str_join(const StringArray *arr, const char *delimiter);  // Caller must free result

// Utility
void str_array_sort(StringArray *arr);
bool str_array_contains(const StringArray *arr, const char *str);
ssize_t str_array_index_of(const StringArray *arr, const char *str);

/*==============================================================================
 * PATH UTILITIES
 *============================================================================*/

// Path manipulation
size_t path_join(char *dest, size_t dest_size, const char *path1, const char *path2);
size_t path_dirname(char *dest, size_t dest_size, const char *path);
size_t path_basename(char *dest, size_t dest_size, const char *path);
size_t path_extension(char *dest, size_t dest_size, const char *path);
size_t path_remove_extension(char *dest, size_t dest_size, const char *path);
size_t path_change_extension(char *dest, size_t dest_size, const char *path, const char *new_ext);
void path_normalize(char *path);  // In-place: convert backslashes, remove trailing slash

// Path queries
bool path_has_extension(const char *path, const char *ext);
bool path_is_absolute(const char *path);
bool path_is_relative(const char *path);

#ifdef __cplusplus
}
#endif

/*==============================================================================
 * IMPLEMENTATION
 *============================================================================*/

#ifdef STRING_UTILS_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

/*------------------------------------------------------------------------------
 * STRING BUILDER IMPLEMENTATION
 *----------------------------------------------------------------------------*/

static void sb_ensure_capacity(StringBuilder *sb, size_t required) {
    if (required <= sb->capacity) return;

    size_t new_capacity = sb->capacity * 2;
    if (new_capacity < required) new_capacity = required;
    if (new_capacity < 16) new_capacity = 16;

    char *new_data = (char *)realloc(sb->data, new_capacity);
    if (new_data) {
        sb->data = new_data;
        sb->capacity = new_capacity;
    }
}

StringBuilder sb_create(size_t initial_capacity) {
    StringBuilder sb = {0};
    if (initial_capacity < 16) initial_capacity = 16;
    sb.data = (char *)malloc(initial_capacity);
    if (sb.data) {
        sb.data[0] = '\0';
        sb.capacity = initial_capacity;
    }
    return sb;
}

StringBuilder sb_from_string(const char *str) {
    StringBuilder sb = {0};
    if (!str) return sb_create(16);

    size_t len = strlen(str);
    sb = sb_create(len + 1);
    if (sb.data) {
        memcpy(sb.data, str, len + 1);
        sb.length = len;
    }
    return sb;
}

void sb_destroy(StringBuilder *sb) {
    if (sb && sb->data) {
        free(sb->data);
        sb->data = NULL;
        sb->length = 0;
        sb->capacity = 0;
    }
}

char* sb_to_string(const StringBuilder *sb) {
    if (!sb || !sb->data) return NULL;
    char *result = (char *)malloc(sb->length + 1);
    if (result) {
        memcpy(result, sb->data, sb->length + 1);
    }
    return result;
}

const char* sb_get(const StringBuilder *sb) {
    return sb ? sb->data : NULL;
}

void sb_clear(StringBuilder *sb) {
    if (sb && sb->data) {
        sb->data[0] = '\0';
        sb->length = 0;
    }
}

void sb_append(StringBuilder *sb, const char *str) {
    if (!sb || !str) return;
    sb_append_n(sb, str, strlen(str));
}

void sb_append_n(StringBuilder *sb, const char *str, size_t n) {
    if (!sb || !str || n == 0) return;

    sb_ensure_capacity(sb, sb->length + n + 1);
    if (sb->data) {
        memcpy(sb->data + sb->length, str, n);
        sb->length += n;
        sb->data[sb->length] = '\0';
    }
}

void sb_append_char(StringBuilder *sb, char c) {
    if (!sb) return;
    sb_ensure_capacity(sb, sb->length + 2);
    if (sb->data) {
        sb->data[sb->length++] = c;
        sb->data[sb->length] = '\0';
    }
}

void sb_append_int(StringBuilder *sb, int value) {
    char buf[32];
    int_to_str(buf, sizeof(buf), value);
    sb_append(sb, buf);
}

void sb_append_float(StringBuilder *sb, float value, int precision) {
    char buf[64];
    float_to_str(buf, sizeof(buf), value, precision);
    sb_append(sb, buf);
}

void sb_append_format(StringBuilder *sb, const char *format, ...) {
    va_list args;
    va_start(args, format);
    sb_append_vformat(sb, format, args);
    va_end(args);
}

void sb_append_vformat(StringBuilder *sb, const char *format, va_list args) {
    if (!sb || !format) return;

    char buf[STR_MAX_FORMAT_LENGTH];
    int len = vsnprintf(buf, sizeof(buf), format, args);
    if (len > 0) {
        sb_append_n(sb, buf, (size_t)len < sizeof(buf) ? (size_t)len : sizeof(buf) - 1);
    }
}

void sb_prepend(StringBuilder *sb, const char *str) {
    sb_insert(sb, 0, str);
}

void sb_insert(StringBuilder *sb, size_t index, const char *str) {
    if (!sb || !str) return;
    if (index > sb->length) index = sb->length;

    size_t str_len = strlen(str);
    sb_ensure_capacity(sb, sb->length + str_len + 1);
    if (sb->data) {
        memmove(sb->data + index + str_len, sb->data + index, sb->length - index + 1);
        memcpy(sb->data + index, str, str_len);
        sb->length += str_len;
    }
}

void sb_remove(StringBuilder *sb, size_t start, size_t length) {
    if (!sb || !sb->data || start >= sb->length) return;

    if (start + length > sb->length) {
        length = sb->length - start;
    }

    memmove(sb->data + start, sb->data + start + length, sb->length - start - length + 1);
    sb->length -= length;
}

void sb_replace(StringBuilder *sb, const char *old_str, const char *new_str) {
    if (!sb || !sb->data || !old_str || !new_str) return;

    char *pos = strstr(sb->data, old_str);
    if (!pos) return;

    size_t index = pos - sb->data;
    size_t old_len = strlen(old_str);
    size_t new_len = strlen(new_str);

    sb_remove(sb, index, old_len);
    sb_insert(sb, index, new_str);
}

void sb_replace_all(StringBuilder *sb, const char *old_str, const char *new_str) {
    if (!sb || !sb->data || !old_str || !new_str) return;
    if (strlen(old_str) == 0) return;

    StringBuilder result = sb_create(sb->length);
    const char *current = sb->data;
    const char *found;
    size_t old_len = strlen(old_str);

    while ((found = strstr(current, old_str)) != NULL) {
        sb_append_n(&result, current, found - current);
        sb_append(&result, new_str);
        current = found + old_len;
    }
    sb_append(&result, current);

    free(sb->data);
    *sb = result;
}

void sb_trim(StringBuilder *sb) {
    sb_trim_left(sb);
    sb_trim_right(sb);
}

void sb_trim_left(StringBuilder *sb) {
    if (!sb || !sb->data || sb->length == 0) return;

    size_t start = 0;
    while (start < sb->length && isspace((unsigned char)sb->data[start])) {
        start++;
    }

    if (start > 0) {
        sb_remove(sb, 0, start);
    }
}

void sb_trim_right(StringBuilder *sb) {
    if (!sb || !sb->data || sb->length == 0) return;

    while (sb->length > 0 && isspace((unsigned char)sb->data[sb->length - 1])) {
        sb->length--;
    }
    sb->data[sb->length] = '\0';
}

void sb_to_upper(StringBuilder *sb) {
    if (!sb || !sb->data) return;
    for (size_t i = 0; i < sb->length; i++) {
        sb->data[i] = toupper((unsigned char)sb->data[i]);
    }
}

void sb_to_lower(StringBuilder *sb) {
    if (!sb || !sb->data) return;
    for (size_t i = 0; i < sb->length; i++) {
        sb->data[i] = tolower((unsigned char)sb->data[i]);
    }
}

void sb_reverse(StringBuilder *sb) {
    if (!sb || !sb->data || sb->length < 2) return;
    for (size_t i = 0, j = sb->length - 1; i < j; i++, j--) {
        char tmp = sb->data[i];
        sb->data[i] = sb->data[j];
        sb->data[j] = tmp;
    }
}

void sb_shrink_to_fit(StringBuilder *sb) {
    if (!sb || !sb->data) return;
    if (sb->capacity > sb->length + 1) {
        char *new_data = (char *)realloc(sb->data, sb->length + 1);
        if (new_data) {
            sb->data = new_data;
            sb->capacity = sb->length + 1;
        }
    }
}

/*------------------------------------------------------------------------------
 * STATIC STRING FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

size_t str_copy(char *dest, size_t dest_size, const char *src) {
    if (!dest || dest_size == 0) return 0;
    if (!src) {
        dest[0] = '\0';
        return 0;
    }

    size_t i;
    for (i = 0; i < dest_size - 1 && src[i]; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
    return i;
}

size_t str_concat(char *dest, size_t dest_size, const char *src) {
    if (!dest || dest_size == 0) return 0;

    size_t dest_len = str_length_max(dest, dest_size);
    if (dest_len >= dest_size - 1) return dest_len;

    return dest_len + str_copy(dest + dest_len, dest_size - dest_len, src);
}

size_t str_format(char *dest, size_t dest_size, const char *format, ...) {
    va_list args;
    va_start(args, format);
    size_t result = str_vformat(dest, dest_size, format, args);
    va_end(args);
    return result;
}

size_t str_vformat(char *dest, size_t dest_size, const char *format, va_list args) {
    if (!dest || dest_size == 0) return 0;
    if (!format) {
        dest[0] = '\0';
        return 0;
    }

    int result = vsnprintf(dest, dest_size, format, args);
    if (result < 0) {
        dest[0] = '\0';
        return 0;
    }
    return (size_t)result < dest_size ? (size_t)result : dest_size - 1;
}

size_t str_length(const char *str) {
    return str ? strlen(str) : 0;
}

size_t str_length_max(const char *str, size_t max_len) {
    if (!str) return 0;
    size_t len = 0;
    while (len < max_len && str[len]) len++;
    return len;
}

int str_compare(const char *a, const char *b) {
    if (!a && !b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    return strcmp(a, b);
}

int str_compare_nocase(const char *a, const char *b) {
    if (!a && !b) return 0;
    if (!a) return -1;
    if (!b) return 1;

    while (*a && *b) {
        int diff = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (diff != 0) return diff;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int str_compare_n(const char *a, const char *b, size_t n) {
    if (!a && !b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    return strncmp(a, b, n);
}

bool str_equals(const char *a, const char *b) {
    return str_compare(a, b) == 0;
}

bool str_equals_nocase(const char *a, const char *b) {
    return str_compare_nocase(a, b) == 0;
}

bool str_starts_with(const char *str, const char *prefix) {
    if (!str || !prefix) return false;
    size_t prefix_len = strlen(prefix);
    return strncmp(str, prefix, prefix_len) == 0;
}

bool str_ends_with(const char *str, const char *suffix) {
    if (!str || !suffix) return false;
    size_t str_len = strlen(str);
    size_t suffix_len = strlen(suffix);
    if (suffix_len > str_len) return false;
    return strcmp(str + str_len - suffix_len, suffix) == 0;
}

bool str_contains(const char *str, const char *substr) {
    if (!str || !substr) return false;
    return strstr(str, substr) != NULL;
}

const char* str_find(const char *str, const char *substr) {
    if (!str || !substr) return NULL;
    return strstr(str, substr);
}

const char* str_find_last(const char *str, const char *substr) {
    if (!str || !substr) return NULL;

    const char *last = NULL;
    const char *current = str;

    while ((current = strstr(current, substr)) != NULL) {
        last = current;
        current++;
    }
    return last;
}

const char* str_find_char(const char *str, char c) {
    if (!str) return NULL;
    return strchr(str, c);
}

const char* str_find_char_last(const char *str, char c) {
    if (!str) return NULL;
    return strrchr(str, c);
}

size_t str_index_of(const char *str, const char *substr) {
    const char *found = str_find(str, substr);
    return found ? (size_t)(found - str) : (size_t)-1;
}

size_t str_index_of_char(const char *str, char c) {
    const char *found = str_find_char(str, c);
    return found ? (size_t)(found - str) : (size_t)-1;
}

void str_to_upper(char *str) {
    if (!str) return;
    while (*str) {
        *str = toupper((unsigned char)*str);
        str++;
    }
}

void str_to_lower(char *str) {
    if (!str) return;
    while (*str) {
        *str = tolower((unsigned char)*str);
        str++;
    }
}

void str_reverse(char *str) {
    if (!str) return;
    size_t len = strlen(str);
    for (size_t i = 0, j = len - 1; i < j; i++, j--) {
        char tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
    }
}

void str_trim(char *str) {
    str_trim_left(str);
    str_trim_right(str);
}

void str_trim_left(char *str) {
    if (!str) return;

    char *start = str;
    while (*start && isspace((unsigned char)*start)) start++;

    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

void str_trim_right(char *str) {
    if (!str) return;

    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        len--;
    }
    str[len] = '\0';
}

size_t str_substring(char *dest, size_t dest_size, const char *src, size_t start, size_t length) {
    if (!dest || dest_size == 0) return 0;
    if (!src) {
        dest[0] = '\0';
        return 0;
    }

    size_t src_len = strlen(src);
    if (start >= src_len) {
        dest[0] = '\0';
        return 0;
    }

    if (start + length > src_len) {
        length = src_len - start;
    }

    if (length >= dest_size) {
        length = dest_size - 1;
    }

    memcpy(dest, src + start, length);
    dest[length] = '\0';
    return length;
}

size_t str_replace(char *dest, size_t dest_size, const char *src, const char *old_str, const char *new_str) {
    if (!dest || dest_size == 0 || !src) return 0;
    if (!old_str || !new_str) {
        return str_copy(dest, dest_size, src);
    }

    const char *found = strstr(src, old_str);
    if (!found) {
        return str_copy(dest, dest_size, src);
    }

    size_t prefix_len = found - src;
    size_t old_len = strlen(old_str);
    size_t new_len = strlen(new_str);
    size_t suffix_len = strlen(found + old_len);

    size_t total = prefix_len + new_len + suffix_len;
    if (total >= dest_size) {
        // Truncate as needed
        str_copy(dest, dest_size, src);
        return dest_size - 1;
    }

    memcpy(dest, src, prefix_len);
    memcpy(dest + prefix_len, new_str, new_len);
    memcpy(dest + prefix_len + new_len, found + old_len, suffix_len + 1);

    return total;
}

size_t str_replace_all(char *dest, size_t dest_size, const char *src, const char *old_str, const char *new_str) {
    if (!dest || dest_size == 0 || !src) return 0;
    if (!old_str || !new_str || strlen(old_str) == 0) {
        return str_copy(dest, dest_size, src);
    }

    StringBuilder sb = sb_from_string(src);
    sb_replace_all(&sb, old_str, new_str);

    size_t result = str_copy(dest, dest_size, sb_get(&sb));
    sb_destroy(&sb);
    return result;
}

bool str_is_digit(char c) { return c >= '0' && c <= '9'; }
bool str_is_alpha(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
bool str_is_alnum(char c) { return str_is_alpha(c) || str_is_digit(c); }
bool str_is_space(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v'; }
bool str_is_upper(char c) { return c >= 'A' && c <= 'Z'; }
bool str_is_lower(char c) { return c >= 'a' && c <= 'z'; }
bool str_is_printable(char c) { return c >= 32 && c < 127; }

bool str_is_numeric(const char *str) {
    if (!str || !*str) return false;
    if (*str == '-' || *str == '+') str++;
    if (!*str) return false;

    bool has_dot = false;
    while (*str) {
        if (*str == '.') {
            if (has_dot) return false;
            has_dot = true;
        } else if (!str_is_digit(*str)) {
            return false;
        }
        str++;
    }
    return true;
}

bool str_is_integer(const char *str) {
    if (!str || !*str) return false;
    if (*str == '-' || *str == '+') str++;
    if (!*str) return false;

    while (*str) {
        if (!str_is_digit(*str)) return false;
        str++;
    }
    return true;
}

bool str_is_float(const char *str) {
    return str_is_numeric(str) && str_contains(str, ".");
}

bool str_is_empty(const char *str) {
    return !str || *str == '\0';
}

bool str_is_blank(const char *str) {
    if (!str) return true;
    while (*str) {
        if (!str_is_space(*str)) return false;
        str++;
    }
    return true;
}

int str_to_int(const char *str, int default_value) {
    if (!str) return default_value;
    char *endptr;
    errno = 0;
    long val = strtol(str, &endptr, 10);
    if (errno != 0 || endptr == str || val < INT_MIN || val > INT_MAX) {
        return default_value;
    }
    return (int)val;
}

long str_to_long(const char *str, long default_value) {
    if (!str) return default_value;
    char *endptr;
    errno = 0;
    long val = strtol(str, &endptr, 10);
    if (errno != 0 || endptr == str) {
        return default_value;
    }
    return val;
}

float str_to_float(const char *str, float default_value) {
    if (!str) return default_value;
    char *endptr;
    errno = 0;
    float val = strtof(str, &endptr);
    if (errno != 0 || endptr == str) {
        return default_value;
    }
    return val;
}

double str_to_double(const char *str, double default_value) {
    if (!str) return default_value;
    char *endptr;
    errno = 0;
    double val = strtod(str, &endptr);
    if (errno != 0 || endptr == str) {
        return default_value;
    }
    return val;
}

bool str_to_bool(const char *str, bool default_value) {
    if (!str) return default_value;
    if (str_equals_nocase(str, "true") || str_equals_nocase(str, "yes") ||
        str_equals_nocase(str, "1") || str_equals_nocase(str, "on")) {
        return true;
    }
    if (str_equals_nocase(str, "false") || str_equals_nocase(str, "no") ||
        str_equals_nocase(str, "0") || str_equals_nocase(str, "off")) {
        return false;
    }
    return default_value;
}

size_t int_to_str(char *dest, size_t dest_size, int value) {
    if (!dest || dest_size == 0) return 0;
    return (size_t)snprintf(dest, dest_size, "%d", value);
}

size_t long_to_str(char *dest, size_t dest_size, long value) {
    if (!dest || dest_size == 0) return 0;
    return (size_t)snprintf(dest, dest_size, "%ld", value);
}

size_t float_to_str(char *dest, size_t dest_size, float value, int precision) {
    if (!dest || dest_size == 0) return 0;
    return (size_t)snprintf(dest, dest_size, "%.*f", precision, value);
}

/*------------------------------------------------------------------------------
 * STRING ARRAY IMPLEMENTATION
 *----------------------------------------------------------------------------*/

StringArray str_array_create(size_t initial_capacity) {
    StringArray arr = {0};
    if (initial_capacity < 4) initial_capacity = 4;
    arr.strings = (char **)malloc(initial_capacity * sizeof(char *));
    if (arr.strings) {
        arr.capacity = initial_capacity;
    }
    return arr;
}

void str_array_destroy(StringArray *arr) {
    if (!arr) return;
    str_array_clear(arr);
    free(arr->strings);
    arr->strings = NULL;
    arr->capacity = 0;
}

static void str_array_grow(StringArray *arr) {
    size_t new_capacity = arr->capacity * 2;
    if (new_capacity < 4) new_capacity = 4;
    char **new_strings = (char **)realloc(arr->strings, new_capacity * sizeof(char *));
    if (new_strings) {
        arr->strings = new_strings;
        arr->capacity = new_capacity;
    }
}

void str_array_push(StringArray *arr, const char *str) {
    if (!arr) return;
    if (arr->count >= arr->capacity) {
        str_array_grow(arr);
    }
    if (arr->count < arr->capacity) {
        arr->strings[arr->count] = str ? strdup(str) : NULL;
        arr->count++;
    }
}

void str_array_pop(StringArray *arr) {
    if (!arr || arr->count == 0) return;
    arr->count--;
    free(arr->strings[arr->count]);
    arr->strings[arr->count] = NULL;
}

void str_array_clear(StringArray *arr) {
    if (!arr) return;
    for (size_t i = 0; i < arr->count; i++) {
        free(arr->strings[i]);
    }
    arr->count = 0;
}

void str_array_remove(StringArray *arr, size_t index) {
    if (!arr || index >= arr->count) return;
    free(arr->strings[index]);
    for (size_t i = index; i < arr->count - 1; i++) {
        arr->strings[i] = arr->strings[i + 1];
    }
    arr->count--;
}

const char* str_array_get(const StringArray *arr, size_t index) {
    if (!arr || index >= arr->count) return NULL;
    return arr->strings[index];
}

StringArray str_split(const char *str, const char *delimiter) {
    StringArray arr = str_array_create(8);
    if (!str || !delimiter || strlen(delimiter) == 0) return arr;

    char *copy = strdup(str);
    if (!copy) return arr;

    size_t delim_len = strlen(delimiter);
    char *current = copy;
    char *found;

    while ((found = strstr(current, delimiter)) != NULL) {
        *found = '\0';
        str_array_push(&arr, current);
        current = found + delim_len;
    }
    str_array_push(&arr, current);

    free(copy);
    return arr;
}

StringArray str_split_lines(const char *str) {
    StringArray arr = str_array_create(8);
    if (!str) return arr;

    const char *start = str;
    const char *current = str;

    while (*current) {
        if (*current == '\n' || (*current == '\r' && *(current + 1) == '\n')) {
            size_t len = current - start;
            char *line = (char *)malloc(len + 1);
            if (line) {
                memcpy(line, start, len);
                line[len] = '\0';
                str_array_push(&arr, line);
                free(line);
            }
            if (*current == '\r') current++;
            current++;
            start = current;
        } else {
            current++;
        }
    }

    // Last line
    if (current > start) {
        str_array_push(&arr, start);
    }

    return arr;
}

char* str_join(const StringArray *arr, const char *delimiter) {
    if (!arr || arr->count == 0) {
        char *empty = (char *)malloc(1);
        if (empty) empty[0] = '\0';
        return empty;
    }

    size_t delim_len = delimiter ? strlen(delimiter) : 0;
    size_t total_len = 0;

    for (size_t i = 0; i < arr->count; i++) {
        if (arr->strings[i]) {
            total_len += strlen(arr->strings[i]);
        }
        if (i < arr->count - 1) {
            total_len += delim_len;
        }
    }

    char *result = (char *)malloc(total_len + 1);
    if (!result) return NULL;

    char *ptr = result;
    for (size_t i = 0; i < arr->count; i++) {
        if (arr->strings[i]) {
            size_t len = strlen(arr->strings[i]);
            memcpy(ptr, arr->strings[i], len);
            ptr += len;
        }
        if (i < arr->count - 1 && delimiter) {
            memcpy(ptr, delimiter, delim_len);
            ptr += delim_len;
        }
    }
    *ptr = '\0';

    return result;
}

static int str_array_compare(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

void str_array_sort(StringArray *arr) {
    if (!arr || arr->count < 2) return;
    qsort(arr->strings, arr->count, sizeof(char *), str_array_compare);
}

bool str_array_contains(const StringArray *arr, const char *str) {
    return str_array_index_of(arr, str) >= 0;
}

ssize_t str_array_index_of(const StringArray *arr, const char *str) {
    if (!arr || !str) return -1;
    for (size_t i = 0; i < arr->count; i++) {
        if (arr->strings[i] && strcmp(arr->strings[i], str) == 0) {
            return (ssize_t)i;
        }
    }
    return -1;
}

/*------------------------------------------------------------------------------
 * PATH UTILITIES IMPLEMENTATION
 *----------------------------------------------------------------------------*/

size_t path_join(char *dest, size_t dest_size, const char *path1, const char *path2) {
    if (!dest || dest_size == 0) return 0;

    size_t len = str_copy(dest, dest_size, path1 ? path1 : "");

    if (len > 0 && len < dest_size - 1) {
        char last = dest[len - 1];
        if (last != '/' && last != '\\') {
            dest[len++] = '/';
            dest[len] = '\0';
        }
    }

    if (path2 && *path2) {
        // Skip leading slashes in path2
        while (*path2 == '/' || *path2 == '\\') path2++;
        len = str_concat(dest, dest_size, path2);
    }

    return len;
}

size_t path_dirname(char *dest, size_t dest_size, const char *path) {
    if (!dest || dest_size == 0) return 0;
    if (!path) {
        dest[0] = '.';
        dest[1] = '\0';
        return 1;
    }

    size_t len = strlen(path);

    // Skip trailing slashes
    while (len > 0 && (path[len - 1] == '/' || path[len - 1] == '\\')) {
        len--;
    }

    // Find last separator
    while (len > 0 && path[len - 1] != '/' && path[len - 1] != '\\') {
        len--;
    }

    // Skip trailing slashes of result
    while (len > 1 && (path[len - 1] == '/' || path[len - 1] == '\\')) {
        len--;
    }

    if (len == 0) {
        dest[0] = '.';
        dest[1] = '\0';
        return 1;
    }

    return str_substring(dest, dest_size, path, 0, len);
}

size_t path_basename(char *dest, size_t dest_size, const char *path) {
    if (!dest || dest_size == 0) return 0;
    if (!path || !*path) {
        dest[0] = '\0';
        return 0;
    }

    size_t len = strlen(path);

    // Skip trailing slashes
    while (len > 0 && (path[len - 1] == '/' || path[len - 1] == '\\')) {
        len--;
    }

    // Find last separator
    size_t start = len;
    while (start > 0 && path[start - 1] != '/' && path[start - 1] != '\\') {
        start--;
    }

    return str_substring(dest, dest_size, path, start, len - start);
}

size_t path_extension(char *dest, size_t dest_size, const char *path) {
    if (!dest || dest_size == 0) return 0;
    dest[0] = '\0';

    if (!path) return 0;

    // Get basename first
    char basename[256];
    path_basename(basename, sizeof(basename), path);

    // Find last dot
    const char *dot = strrchr(basename, '.');
    if (!dot || dot == basename) {
        return 0;
    }

    return str_copy(dest, dest_size, dot);
}

size_t path_remove_extension(char *dest, size_t dest_size, const char *path) {
    if (!dest || dest_size == 0) return 0;
    if (!path) {
        dest[0] = '\0';
        return 0;
    }

    size_t len = str_copy(dest, dest_size, path);

    // Find last dot, but not before last separator
    char *last_sep = strrchr(dest, '/');
    char *last_sep2 = strrchr(dest, '\\');
    if (last_sep2 > last_sep) last_sep = last_sep2;

    char *dot = strrchr(dest, '.');
    if (dot && (!last_sep || dot > last_sep)) {
        *dot = '\0';
        return dot - dest;
    }

    return len;
}

size_t path_change_extension(char *dest, size_t dest_size, const char *path, const char *new_ext) {
    if (!dest || dest_size == 0) return 0;

    size_t len = path_remove_extension(dest, dest_size, path);

    if (new_ext && *new_ext) {
        if (*new_ext != '.') {
            len = str_concat(dest, dest_size, ".");
        }
        len = str_concat(dest, dest_size, new_ext);
    }

    return len;
}

void path_normalize(char *path) {
    if (!path) return;

    // Convert backslashes to forward slashes
    for (char *p = path; *p; p++) {
        if (*p == '\\') *p = '/';
    }

    // Remove trailing slash (unless it's the root)
    size_t len = strlen(path);
    while (len > 1 && path[len - 1] == '/') {
        path[--len] = '\0';
    }
}

bool path_has_extension(const char *path, const char *ext) {
    if (!path || !ext) return false;

    char path_ext[64];
    path_extension(path_ext, sizeof(path_ext), path);

    // Compare without the dot if ext doesn't have one
    const char *cmp_ext = path_ext;
    const char *cmp_expected = ext;

    if (*cmp_ext == '.' && *cmp_expected != '.') cmp_ext++;
    if (*cmp_expected == '.' && *cmp_ext != '.') cmp_expected++;

    return str_equals_nocase(cmp_ext, cmp_expected);
}

bool path_is_absolute(const char *path) {
    if (!path || !*path) return false;
    // Unix absolute path
    if (path[0] == '/') return true;
    // Windows absolute path (C:\, D:\, etc.)
    if (str_is_alpha(path[0]) && path[1] == ':' && (path[2] == '/' || path[2] == '\\')) {
        return true;
    }
    return false;
}

bool path_is_relative(const char *path) {
    return !path_is_absolute(path);
}

#endif // STRING_UTILS_IMPLEMENTATION

#endif // STRING_UTILS_H
