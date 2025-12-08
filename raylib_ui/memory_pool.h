/*
 * memory_pool.h - Memory Pool Allocator
 *
 * Efficient memory allocation for fixed-size objects. Perfect for game
 * entities, particles, and other frequently allocated/deallocated objects.
 *
 * USAGE:
 *   #define MEMORY_POOL_IMPLEMENTATION
 *   #include "memory_pool.h"
 *
 * EXAMPLE:
 *   // Create pool for 1000 particles (64 bytes each)
 *   MemPool pool;
 *   mempool_init(&pool, sizeof(Particle), 1000);
 *
 *   // Allocate
 *   Particle *p = (Particle *)mempool_alloc(&pool);
 *
 *   // Free
 *   mempool_free(&pool, p);
 *
 *   // Cleanup
 *   mempool_destroy(&pool);
 *
 * LICENSE: MIT (same as raylib)
 */

#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 * CONFIGURATION
 *============================================================================*/

#ifndef MEMPOOL_ALIGNMENT
    #define MEMPOOL_ALIGNMENT 16
#endif

/*==============================================================================
 * TYPE DEFINITIONS
 *============================================================================*/

// Free list node (stored in free blocks)
typedef struct MemPoolFreeNode {
    struct MemPoolFreeNode *next;
} MemPoolFreeNode;

// Memory block (for expandable pools)
typedef struct MemPoolBlock {
    struct MemPoolBlock *next;
    size_t capacity;
    uint8_t data[];
} MemPoolBlock;

// Fixed-size memory pool
typedef struct MemPool {
    size_t item_size;           // Size of each item (aligned)
    size_t block_capacity;      // Items per block
    size_t total_items;         // Total items across all blocks
    size_t allocated_count;     // Currently allocated items
    MemPoolFreeNode *free_list;
    MemPoolBlock *blocks;
    bool expandable;            // Auto-expand when full
} MemPool;

// Stack allocator (for temporary allocations)
typedef struct StackAllocator {
    uint8_t *buffer;
    size_t size;
    size_t offset;
    size_t prev_offset;         // For popping single allocations
} StackAllocator;

// Arena allocator (reset all at once)
typedef struct Arena {
    uint8_t *buffer;
    size_t size;
    size_t offset;
    struct Arena *next;         // For chained arenas
    bool owns_memory;
} Arena;

/*==============================================================================
 * MEMORY POOL FUNCTIONS
 *============================================================================*/

// Initialize a memory pool
bool mempool_init(MemPool *pool, size_t item_size, size_t capacity);

// Initialize with auto-expansion
bool mempool_init_expandable(MemPool *pool, size_t item_size, size_t initial_capacity);

// Destroy the pool
void mempool_destroy(MemPool *pool);

// Allocate from pool
void* mempool_alloc(MemPool *pool);

// Allocate and zero-initialize
void* mempool_calloc(MemPool *pool);

// Free an item back to pool
void mempool_free(MemPool *pool, void *ptr);

// Reset pool (free all items but keep memory)
void mempool_reset(MemPool *pool);

// Get statistics
size_t mempool_get_allocated_count(const MemPool *pool);
size_t mempool_get_free_count(const MemPool *pool);
size_t mempool_get_capacity(const MemPool *pool);
size_t mempool_get_memory_usage(const MemPool *pool);
bool mempool_is_full(const MemPool *pool);
bool mempool_is_empty(const MemPool *pool);

// Check if pointer belongs to pool
bool mempool_owns(const MemPool *pool, const void *ptr);

// Iterate over all allocated items (callback returns false to stop)
typedef bool (*MemPoolIterCallback)(void *item, void *user_data);
void mempool_foreach(MemPool *pool, MemPoolIterCallback callback, void *user_data);

/*==============================================================================
 * STACK ALLOCATOR FUNCTIONS
 *============================================================================*/

// Initialize stack allocator with given buffer
void stack_init(StackAllocator *stack, void *buffer, size_t size);

// Create stack allocator (allocates buffer)
StackAllocator* stack_create(size_t size);

// Destroy stack allocator
void stack_destroy(StackAllocator *stack);

// Allocate from stack
void* stack_alloc(StackAllocator *stack, size_t size);

// Allocate aligned
void* stack_alloc_aligned(StackAllocator *stack, size_t size, size_t alignment);

// Pop last allocation
void stack_pop(StackAllocator *stack);

// Reset stack (free all)
void stack_reset(StackAllocator *stack);

// Get remaining space
size_t stack_get_remaining(const StackAllocator *stack);

// Get used space
size_t stack_get_used(const StackAllocator *stack);

// Save/restore stack state
typedef size_t StackMark;
StackMark stack_save(const StackAllocator *stack);
void stack_restore(StackAllocator *stack, StackMark mark);

/*==============================================================================
 * ARENA ALLOCATOR FUNCTIONS
 *============================================================================*/

// Initialize arena with given buffer
void arena_init(Arena *arena, void *buffer, size_t size);

// Create arena (allocates buffer)
Arena* arena_create(size_t size);

// Destroy arena
void arena_destroy(Arena *arena);

// Allocate from arena
void* arena_alloc(Arena *arena, size_t size);

// Allocate aligned
void* arena_alloc_aligned(Arena *arena, size_t size, size_t alignment);

// Allocate and zero-initialize
void* arena_calloc(Arena *arena, size_t size);

// Reset arena (free all)
void arena_reset(Arena *arena);

// Get remaining space
size_t arena_get_remaining(const Arena *arena);

// Get used space
size_t arena_get_used(const Arena *arena);

// Allocate string (copies and null-terminates)
char* arena_strdup(Arena *arena, const char *str);

// Formatted string allocation
char* arena_sprintf(Arena *arena, const char *fmt, ...);

/*==============================================================================
 * HELPER MACROS
 *============================================================================*/

// Typed allocation from pool
#define MEMPOOL_ALLOC(pool, type) ((type *)mempool_alloc(pool))
#define MEMPOOL_CALLOC(pool, type) ((type *)mempool_calloc(pool))

// Typed allocation from arena
#define ARENA_ALLOC(arena, type) ((type *)arena_alloc(arena, sizeof(type)))
#define ARENA_ALLOC_ARRAY(arena, type, count) ((type *)arena_alloc(arena, sizeof(type) * (count)))
#define ARENA_CALLOC(arena, type) ((type *)arena_calloc(arena, sizeof(type)))

// Typed allocation from stack
#define STACK_ALLOC(stack, type) ((type *)stack_alloc(stack, sizeof(type)))
#define STACK_ALLOC_ARRAY(stack, type, count) ((type *)stack_alloc(stack, sizeof(type) * (count)))

/*==============================================================================
 * UTILITY FUNCTIONS
 *============================================================================*/

// Align size/pointer to alignment
size_t align_up(size_t value, size_t alignment);
void* align_ptr(void *ptr, size_t alignment);

// Calculate aligned item size for pool
size_t mempool_calc_item_size(size_t base_size);

#ifdef __cplusplus
}
#endif

/*==============================================================================
 * IMPLEMENTATION
 *============================================================================*/

#ifdef MEMORY_POOL_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

/*------------------------------------------------------------------------------
 * UTILITY FUNCTIONS IMPLEMENTATION
 *----------------------------------------------------------------------------*/

size_t align_up(size_t value, size_t alignment) {
    return (value + alignment - 1) & ~(alignment - 1);
}

void* align_ptr(void *ptr, size_t alignment) {
    uintptr_t addr = (uintptr_t)ptr;
    uintptr_t aligned = (addr + alignment - 1) & ~(alignment - 1);
    return (void *)aligned;
}

size_t mempool_calc_item_size(size_t base_size) {
    // Ensure minimum size for free list pointer
    if (base_size < sizeof(MemPoolFreeNode)) {
        base_size = sizeof(MemPoolFreeNode);
    }
    // Align to MEMPOOL_ALIGNMENT
    return align_up(base_size, MEMPOOL_ALIGNMENT);
}

/*------------------------------------------------------------------------------
 * MEMORY POOL IMPLEMENTATION
 *----------------------------------------------------------------------------*/

static MemPoolBlock* mempool_create_block(size_t item_size, size_t capacity) {
    size_t block_size = sizeof(MemPoolBlock) + item_size * capacity;
    MemPoolBlock *block = (MemPoolBlock *)malloc(block_size);
    if (!block) return NULL;

    block->next = NULL;
    block->capacity = capacity;

    return block;
}

static void mempool_init_free_list(MemPool *pool, MemPoolBlock *block) {
    uint8_t *ptr = block->data;
    for (size_t i = 0; i < block->capacity - 1; i++) {
        MemPoolFreeNode *node = (MemPoolFreeNode *)ptr;
        node->next = (MemPoolFreeNode *)(ptr + pool->item_size);
        ptr += pool->item_size;
    }

    // Last node points to existing free list
    MemPoolFreeNode *last = (MemPoolFreeNode *)ptr;
    last->next = pool->free_list;
    pool->free_list = (MemPoolFreeNode *)block->data;
}

bool mempool_init(MemPool *pool, size_t item_size, size_t capacity) {
    if (!pool || capacity == 0) return false;

    memset(pool, 0, sizeof(MemPool));
    pool->item_size = mempool_calc_item_size(item_size);
    pool->block_capacity = capacity;
    pool->expandable = false;

    MemPoolBlock *block = mempool_create_block(pool->item_size, capacity);
    if (!block) return false;

    pool->blocks = block;
    pool->total_items = capacity;

    mempool_init_free_list(pool, block);

    return true;
}

bool mempool_init_expandable(MemPool *pool, size_t item_size, size_t initial_capacity) {
    if (!mempool_init(pool, item_size, initial_capacity)) {
        return false;
    }
    pool->expandable = true;
    return true;
}

void mempool_destroy(MemPool *pool) {
    if (!pool) return;

    MemPoolBlock *block = pool->blocks;
    while (block) {
        MemPoolBlock *next = block->next;
        free(block);
        block = next;
    }

    memset(pool, 0, sizeof(MemPool));
}

void* mempool_alloc(MemPool *pool) {
    if (!pool) return NULL;

    if (!pool->free_list) {
        if (!pool->expandable) {
            return NULL;  // Pool is full
        }

        // Expand pool
        MemPoolBlock *new_block = mempool_create_block(pool->item_size, pool->block_capacity);
        if (!new_block) return NULL;

        new_block->next = pool->blocks;
        pool->blocks = new_block;
        pool->total_items += pool->block_capacity;

        mempool_init_free_list(pool, new_block);
    }

    MemPoolFreeNode *node = pool->free_list;
    pool->free_list = node->next;
    pool->allocated_count++;

    return (void *)node;
}

void* mempool_calloc(MemPool *pool) {
    void *ptr = mempool_alloc(pool);
    if (ptr) {
        memset(ptr, 0, pool->item_size);
    }
    return ptr;
}

void mempool_free(MemPool *pool, void *ptr) {
    if (!pool || !ptr) return;

    // Debug: check if pointer belongs to pool
#ifdef DEBUG
    if (!mempool_owns(pool, ptr)) {
        return;  // Invalid pointer
    }
#endif

    MemPoolFreeNode *node = (MemPoolFreeNode *)ptr;
    node->next = pool->free_list;
    pool->free_list = node;
    pool->allocated_count--;
}

void mempool_reset(MemPool *pool) {
    if (!pool) return;

    pool->free_list = NULL;
    pool->allocated_count = 0;

    // Rebuild free list from all blocks
    for (MemPoolBlock *block = pool->blocks; block; block = block->next) {
        mempool_init_free_list(pool, block);
    }
}

size_t mempool_get_allocated_count(const MemPool *pool) {
    return pool ? pool->allocated_count : 0;
}

size_t mempool_get_free_count(const MemPool *pool) {
    return pool ? pool->total_items - pool->allocated_count : 0;
}

size_t mempool_get_capacity(const MemPool *pool) {
    return pool ? pool->total_items : 0;
}

size_t mempool_get_memory_usage(const MemPool *pool) {
    if (!pool) return 0;

    size_t usage = 0;
    for (MemPoolBlock *block = pool->blocks; block; block = block->next) {
        usage += sizeof(MemPoolBlock) + pool->item_size * block->capacity;
    }
    return usage;
}

bool mempool_is_full(const MemPool *pool) {
    return pool && pool->free_list == NULL && !pool->expandable;
}

bool mempool_is_empty(const MemPool *pool) {
    return pool && pool->allocated_count == 0;
}

bool mempool_owns(const MemPool *pool, const void *ptr) {
    if (!pool || !ptr) return false;

    const uint8_t *p = (const uint8_t *)ptr;

    for (MemPoolBlock *block = pool->blocks; block; block = block->next) {
        const uint8_t *start = block->data;
        const uint8_t *end = start + pool->item_size * block->capacity;

        if (p >= start && p < end) {
            // Check alignment
            size_t offset = p - start;
            return (offset % pool->item_size) == 0;
        }
    }

    return false;
}

void mempool_foreach(MemPool *pool, MemPoolIterCallback callback, void *user_data) {
    if (!pool || !callback) return;

    // Build a set of free pointers for fast lookup
    // This is O(n) for the free list, then O(n) for iteration
    // For a more efficient implementation, consider using a bitmap

    // Simple approach: iterate all slots and check if in free list
    for (MemPoolBlock *block = pool->blocks; block; block = block->next) {
        uint8_t *ptr = block->data;

        for (size_t i = 0; i < block->capacity; i++) {
            // Check if this slot is in the free list
            bool is_free = false;
            for (MemPoolFreeNode *node = pool->free_list; node; node = node->next) {
                if ((void *)node == (void *)ptr) {
                    is_free = true;
                    break;
                }
            }

            if (!is_free) {
                if (!callback(ptr, user_data)) {
                    return;  // Callback requested stop
                }
            }

            ptr += pool->item_size;
        }
    }
}

/*------------------------------------------------------------------------------
 * STACK ALLOCATOR IMPLEMENTATION
 *----------------------------------------------------------------------------*/

void stack_init(StackAllocator *stack, void *buffer, size_t size) {
    if (!stack) return;

    stack->buffer = (uint8_t *)buffer;
    stack->size = size;
    stack->offset = 0;
    stack->prev_offset = 0;
}

StackAllocator* stack_create(size_t size) {
    StackAllocator *stack = (StackAllocator *)malloc(sizeof(StackAllocator) + size);
    if (!stack) return NULL;

    stack->buffer = (uint8_t *)(stack + 1);
    stack->size = size;
    stack->offset = 0;
    stack->prev_offset = 0;

    return stack;
}

void stack_destroy(StackAllocator *stack) {
    if (stack) {
        free(stack);
    }
}

void* stack_alloc(StackAllocator *stack, size_t size) {
    return stack_alloc_aligned(stack, size, MEMPOOL_ALIGNMENT);
}

void* stack_alloc_aligned(StackAllocator *stack, size_t size, size_t alignment) {
    if (!stack || size == 0) return NULL;

    // Calculate aligned offset
    size_t aligned_offset = align_up(stack->offset, alignment);

    if (aligned_offset + size > stack->size) {
        return NULL;  // Out of memory
    }

    stack->prev_offset = stack->offset;
    stack->offset = aligned_offset + size;

    return stack->buffer + aligned_offset;
}

void stack_pop(StackAllocator *stack) {
    if (stack) {
        stack->offset = stack->prev_offset;
    }
}

void stack_reset(StackAllocator *stack) {
    if (stack) {
        stack->offset = 0;
        stack->prev_offset = 0;
    }
}

size_t stack_get_remaining(const StackAllocator *stack) {
    return stack ? stack->size - stack->offset : 0;
}

size_t stack_get_used(const StackAllocator *stack) {
    return stack ? stack->offset : 0;
}

StackMark stack_save(const StackAllocator *stack) {
    return stack ? stack->offset : 0;
}

void stack_restore(StackAllocator *stack, StackMark mark) {
    if (stack && mark <= stack->offset) {
        stack->offset = mark;
        stack->prev_offset = mark;
    }
}

/*------------------------------------------------------------------------------
 * ARENA ALLOCATOR IMPLEMENTATION
 *----------------------------------------------------------------------------*/

void arena_init(Arena *arena, void *buffer, size_t size) {
    if (!arena) return;

    arena->buffer = (uint8_t *)buffer;
    arena->size = size;
    arena->offset = 0;
    arena->next = NULL;
    arena->owns_memory = false;
}

Arena* arena_create(size_t size) {
    Arena *arena = (Arena *)malloc(sizeof(Arena));
    if (!arena) return NULL;

    arena->buffer = (uint8_t *)malloc(size);
    if (!arena->buffer) {
        free(arena);
        return NULL;
    }

    arena->size = size;
    arena->offset = 0;
    arena->next = NULL;
    arena->owns_memory = true;

    return arena;
}

void arena_destroy(Arena *arena) {
    while (arena) {
        Arena *next = arena->next;

        if (arena->owns_memory) {
            free(arena->buffer);
            free(arena);
        }

        arena = next;
    }
}

void* arena_alloc(Arena *arena, size_t size) {
    return arena_alloc_aligned(arena, size, MEMPOOL_ALIGNMENT);
}

void* arena_alloc_aligned(Arena *arena, size_t size, size_t alignment) {
    if (!arena || size == 0) return NULL;

    // Try to allocate from current arena
    size_t aligned_offset = align_up(arena->offset, alignment);

    if (aligned_offset + size <= arena->size) {
        arena->offset = aligned_offset + size;
        return arena->buffer + aligned_offset;
    }

    // Try next arena
    if (arena->next) {
        return arena_alloc_aligned(arena->next, size, alignment);
    }

    // Create new arena (at least as big as current or requested size)
    size_t new_size = arena->size > size ? arena->size : size * 2;
    Arena *new_arena = arena_create(new_size);
    if (!new_arena) return NULL;

    arena->next = new_arena;
    return arena_alloc_aligned(new_arena, size, alignment);
}

void* arena_calloc(Arena *arena, size_t size) {
    void *ptr = arena_alloc(arena, size);
    if (ptr) {
        memset(ptr, 0, size);
    }
    return ptr;
}

void arena_reset(Arena *arena) {
    while (arena) {
        arena->offset = 0;
        arena = arena->next;
    }
}

size_t arena_get_remaining(const Arena *arena) {
    if (!arena) return 0;
    size_t remaining = arena->size - arena->offset;
    if (arena->next) {
        remaining += arena_get_remaining(arena->next);
    }
    return remaining;
}

size_t arena_get_used(const Arena *arena) {
    if (!arena) return 0;
    size_t used = arena->offset;
    if (arena->next) {
        used += arena_get_used(arena->next);
    }
    return used;
}

char* arena_strdup(Arena *arena, const char *str) {
    if (!arena || !str) return NULL;

    size_t len = strlen(str);
    char *copy = (char *)arena_alloc(arena, len + 1);
    if (copy) {
        memcpy(copy, str, len + 1);
    }
    return copy;
}

char* arena_sprintf(Arena *arena, const char *fmt, ...) {
    if (!arena || !fmt) return NULL;

    va_list args1, args2;
    va_start(args1, fmt);
    va_copy(args2, args1);

    // Get required size
    int size = vsnprintf(NULL, 0, fmt, args1);
    va_end(args1);

    if (size < 0) {
        va_end(args2);
        return NULL;
    }

    char *str = (char *)arena_alloc(arena, size + 1);
    if (str) {
        vsnprintf(str, size + 1, fmt, args2);
    }

    va_end(args2);
    return str;
}

#endif // MEMORY_POOL_IMPLEMENTATION

#endif // MEMORY_POOL_H
