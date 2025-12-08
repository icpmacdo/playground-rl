/*
 * dynamic_array.h - Type-Safe Dynamic Arrays for C
 *
 * A flexible, macro-based dynamic array implementation that works with any type.
 * Inspired by stb_ds.h but simplified for common use cases.
 *
 * USAGE:
 *   #define DYNAMIC_ARRAY_IMPLEMENTATION
 *   #include "dynamic_array.h"
 *
 * EXAMPLE:
 *   int *numbers = NULL;
 *   da_push(numbers, 42);
 *   da_push(numbers, 100);
 *   printf("Count: %zu\n", da_count(numbers));
 *   for (size_t i = 0; i < da_count(numbers); i++) {
 *       printf("%d\n", numbers[i]);
 *   }
 *   da_free(numbers);
 *
 * LICENSE: MIT (same as raylib)
 */

#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 * CONFIGURATION
 *============================================================================*/

#ifndef DA_INITIAL_CAPACITY
    #define DA_INITIAL_CAPACITY 8
#endif

#ifndef DA_GROWTH_FACTOR
    #define DA_GROWTH_FACTOR 2
#endif

/*==============================================================================
 * INTERNAL HEADER STRUCTURE
 *============================================================================*/

typedef struct DaHeader {
    size_t count;
    size_t capacity;
} DaHeader;

/*==============================================================================
 * INTERNAL FUNCTIONS (Declaration)
 *============================================================================*/

void *da_grow_internal(void *arr, size_t elem_size, size_t min_capacity);
void *da_insert_internal(void *arr, size_t elem_size, size_t index, size_t count);
void da_remove_internal(void *arr, size_t elem_size, size_t index, size_t count);

/*==============================================================================
 * MACROS - Main API
 *============================================================================*/

// Get the header from an array pointer
#define da_header(arr) ((DaHeader *)((char *)(arr) - sizeof(DaHeader)))

// Get number of elements
#define da_count(arr) ((arr) ? da_header(arr)->count : 0)

// Get allocated capacity
#define da_capacity(arr) ((arr) ? da_header(arr)->capacity : 0)

// Check if array is empty
#define da_empty(arr) (da_count(arr) == 0)

// Get first element (must not be empty)
#define da_first(arr) ((arr)[0])

// Get last element (must not be empty)
#define da_last(arr) ((arr)[da_count(arr) - 1])

// Free the array
#define da_free(arr) \
    do { \
        if (arr) { \
            free(da_header(arr)); \
            (arr) = NULL; \
        } \
    } while (0)

// Clear the array (keep capacity)
#define da_clear(arr) \
    do { \
        if (arr) da_header(arr)->count = 0; \
    } while (0)

// Reserve capacity (pre-allocate memory)
#define da_reserve(arr, n) \
    do { \
        if ((n) > da_capacity(arr)) { \
            (arr) = da_grow_internal(arr, sizeof(*(arr)), n); \
        } \
    } while (0)

// Shrink capacity to fit current count
#define da_shrink_to_fit(arr) \
    do { \
        if ((arr) && da_count(arr) < da_capacity(arr)) { \
            size_t new_cap = da_count(arr) > 0 ? da_count(arr) : 1; \
            (arr) = da_grow_internal(arr, sizeof(*(arr)), new_cap); \
        } \
    } while (0)

// Push element to back
#define da_push(arr, value) \
    do { \
        da_maybe_grow(arr, 1); \
        (arr)[da_header(arr)->count++] = (value); \
    } while (0)

// Pop element from back (returns the value)
#define da_pop(arr) ((arr)[--da_header(arr)->count])

// Push multiple elements
#define da_push_array(arr, items, n) \
    do { \
        da_maybe_grow(arr, n); \
        memcpy(&(arr)[da_count(arr)], items, (n) * sizeof(*(arr))); \
        da_header(arr)->count += (n); \
    } while (0)

// Insert element at index
#define da_insert(arr, index, value) \
    do { \
        (arr) = da_insert_internal(arr, sizeof(*(arr)), index, 1); \
        (arr)[index] = (value); \
    } while (0)

// Insert multiple elements at index
#define da_insert_array(arr, index, items, n) \
    do { \
        (arr) = da_insert_internal(arr, sizeof(*(arr)), index, n); \
        memcpy(&(arr)[index], items, (n) * sizeof(*(arr))); \
    } while (0)

// Remove element at index
#define da_remove(arr, index) \
    da_remove_internal(arr, sizeof(*(arr)), index, 1)

// Remove n elements starting at index
#define da_remove_range(arr, index, n) \
    da_remove_internal(arr, sizeof(*(arr)), index, n)

// Remove element by swapping with last (O(1) but doesn't preserve order)
#define da_remove_swap(arr, index) \
    do { \
        if ((index) < da_count(arr) - 1) { \
            (arr)[index] = da_last(arr); \
        } \
        da_header(arr)->count--; \
    } while (0)

// Resize array to specific count
#define da_resize(arr, n) \
    do { \
        da_reserve(arr, n); \
        if (arr) da_header(arr)->count = (n); \
    } while (0)

// Resize and fill with value
#define da_resize_fill(arr, n, value) \
    do { \
        size_t old_count = da_count(arr); \
        da_resize(arr, n); \
        for (size_t i = old_count; i < (n); i++) { \
            (arr)[i] = (value); \
        } \
    } while (0)

// Internal: ensure capacity for n more elements
#define da_maybe_grow(arr, n) \
    do { \
        if (da_count(arr) + (n) > da_capacity(arr)) { \
            size_t new_cap = da_capacity(arr) * DA_GROWTH_FACTOR; \
            if (new_cap < da_count(arr) + (n)) { \
                new_cap = da_count(arr) + (n); \
            } \
            if (new_cap < DA_INITIAL_CAPACITY) { \
                new_cap = DA_INITIAL_CAPACITY; \
            } \
            (arr) = da_grow_internal(arr, sizeof(*(arr)), new_cap); \
        } \
    } while (0)

/*==============================================================================
 * ITERATION MACROS
 *============================================================================*/

// For-each loop (read-only)
#define da_foreach(arr, var) \
    for (size_t var##_index = 0, var##_loop = 1; var##_loop; var##_loop = 0) \
        for (typeof(*(arr)) *var = (arr); \
             var##_index < da_count(arr) && (var = &(arr)[var##_index], 1); \
             var##_index++)

// For-each with index
#define da_foreach_i(arr, var, idx) \
    for (size_t idx = 0; idx < da_count(arr); idx++) \
        for (typeof(*(arr)) *var = &(arr)[idx], *var##_once = (void*)1; \
             var##_once; var##_once = NULL)

// Reverse iteration
#define da_foreach_reverse(arr, var) \
    for (size_t var##_index = da_count(arr); var##_index-- > 0;) \
        for (typeof(*(arr)) *var = &(arr)[var##_index], *var##_once = (void*)1; \
             var##_once; var##_once = NULL)

/*==============================================================================
 * SEARCH AND SORT MACROS
 *============================================================================*/

// Find first element matching predicate (returns index or -1)
#define da_find(arr, pred) \
    ({ \
        ssize_t result = -1; \
        for (size_t i = 0; i < da_count(arr); i++) { \
            if (pred((arr)[i])) { \
                result = (ssize_t)i; \
                break; \
            } \
        } \
        result; \
    })

// Find first element equal to value (returns index or -1)
#define da_index_of(arr, value) \
    ({ \
        ssize_t result = -1; \
        for (size_t i = 0; i < da_count(arr); i++) { \
            if ((arr)[i] == (value)) { \
                result = (ssize_t)i; \
                break; \
            } \
        } \
        result; \
    })

// Check if array contains value
#define da_contains(arr, value) (da_index_of(arr, value) >= 0)

// Sort array using comparison function
#define da_sort(arr, cmp) \
    do { \
        if (da_count(arr) > 1) { \
            qsort(arr, da_count(arr), sizeof(*(arr)), cmp); \
        } \
    } while (0)

// Reverse array in place
#define da_reverse(arr) \
    do { \
        for (size_t i = 0, j = da_count(arr) - 1; i < j; i++, j--) { \
            typeof(*(arr)) temp = (arr)[i]; \
            (arr)[i] = (arr)[j]; \
            (arr)[j] = temp; \
        } \
    } while (0)

/*==============================================================================
 * UTILITY MACROS
 *============================================================================*/

// Create a copy of the array
#define da_copy(arr) \
    ({ \
        typeof(arr) copy = NULL; \
        if (da_count(arr) > 0) { \
            da_reserve(copy, da_count(arr)); \
            memcpy(copy, arr, da_count(arr) * sizeof(*(arr))); \
            da_header(copy)->count = da_count(arr); \
        } \
        copy; \
    })

// Concatenate two arrays (appends src to dst)
#define da_concat(dst, src) \
    da_push_array(dst, src, da_count(src))

// Get pointer to element at index (with bounds checking)
#define da_get(arr, index) \
    ((index) < da_count(arr) ? &(arr)[index] : NULL)

// Set element at index (with bounds checking)
#define da_set(arr, index, value) \
    do { \
        if ((index) < da_count(arr)) { \
            (arr)[index] = (value); \
        } \
    } while (0)

#ifdef __cplusplus
}
#endif

/*==============================================================================
 * IMPLEMENTATION
 *============================================================================*/

#ifdef DYNAMIC_ARRAY_IMPLEMENTATION

void *da_grow_internal(void *arr, size_t elem_size, size_t min_capacity) {
    size_t new_capacity = min_capacity;

    // Round up to next power of 2 for better memory alignment
    new_capacity--;
    new_capacity |= new_capacity >> 1;
    new_capacity |= new_capacity >> 2;
    new_capacity |= new_capacity >> 4;
    new_capacity |= new_capacity >> 8;
    new_capacity |= new_capacity >> 16;
    #if SIZE_MAX > 0xFFFFFFFF
    new_capacity |= new_capacity >> 32;
    #endif
    new_capacity++;

    if (new_capacity < DA_INITIAL_CAPACITY) {
        new_capacity = DA_INITIAL_CAPACITY;
    }

    size_t new_size = sizeof(DaHeader) + new_capacity * elem_size;

    DaHeader *header;
    if (arr) {
        header = realloc(da_header(arr), new_size);
    } else {
        header = malloc(new_size);
        if (header) {
            header->count = 0;
        }
    }

    if (!header) {
        return arr;  // Allocation failed, return original
    }

    header->capacity = new_capacity;
    return (char *)header + sizeof(DaHeader);
}

void *da_insert_internal(void *arr, size_t elem_size, size_t index, size_t count) {
    if (!arr) {
        arr = da_grow_internal(NULL, elem_size, count);
        if (arr) {
            da_header(arr)->count = count;
        }
        return arr;
    }

    DaHeader *header = da_header(arr);
    size_t old_count = header->count;

    if (index > old_count) {
        index = old_count;
    }

    // Grow if needed
    if (old_count + count > header->capacity) {
        size_t new_cap = header->capacity * DA_GROWTH_FACTOR;
        if (new_cap < old_count + count) {
            new_cap = old_count + count;
        }
        arr = da_grow_internal(arr, elem_size, new_cap);
        header = da_header(arr);
    }

    // Shift elements to make room
    if (index < old_count) {
        char *base = (char *)arr;
        memmove(base + (index + count) * elem_size,
                base + index * elem_size,
                (old_count - index) * elem_size);
    }

    header->count = old_count + count;
    return arr;
}

void da_remove_internal(void *arr, size_t elem_size, size_t index, size_t count) {
    if (!arr) return;

    DaHeader *header = da_header(arr);

    if (index >= header->count) return;

    if (index + count > header->count) {
        count = header->count - index;
    }

    // Shift elements down
    if (index + count < header->count) {
        char *base = (char *)arr;
        memmove(base + index * elem_size,
                base + (index + count) * elem_size,
                (header->count - index - count) * elem_size);
    }

    header->count -= count;
}

#endif // DYNAMIC_ARRAY_IMPLEMENTATION

/*==============================================================================
 * TYPED ARRAY GENERATOR (Optional)
 *
 * Use this macro to generate type-specific wrapper functions for cleaner code
 * in projects that don't want to use typeof() or statement expressions.
 *============================================================================*/

#define DA_DEFINE_TYPE(TYPE, PREFIX) \
    typedef TYPE* PREFIX##_array; \
    \
    static inline PREFIX##_array PREFIX##_create(void) { \
        return NULL; \
    } \
    \
    static inline void PREFIX##_destroy(PREFIX##_array *arr) { \
        da_free(*arr); \
    } \
    \
    static inline size_t PREFIX##_count(PREFIX##_array arr) { \
        return da_count(arr); \
    } \
    \
    static inline size_t PREFIX##_capacity(PREFIX##_array arr) { \
        return da_capacity(arr); \
    } \
    \
    static inline bool PREFIX##_empty(PREFIX##_array arr) { \
        return da_empty(arr); \
    } \
    \
    static inline void PREFIX##_push(PREFIX##_array *arr, TYPE value) { \
        da_push(*arr, value); \
    } \
    \
    static inline TYPE PREFIX##_pop(PREFIX##_array *arr) { \
        return da_pop(*arr); \
    } \
    \
    static inline void PREFIX##_clear(PREFIX##_array *arr) { \
        da_clear(*arr); \
    } \
    \
    static inline TYPE* PREFIX##_get(PREFIX##_array arr, size_t index) { \
        return da_get(arr, index); \
    } \
    \
    static inline void PREFIX##_remove(PREFIX##_array *arr, size_t index) { \
        da_remove(*arr, index); \
    }

#endif // DYNAMIC_ARRAY_H
