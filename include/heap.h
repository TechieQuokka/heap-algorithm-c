#ifndef HEAP_H
#define HEAP_H

#include <stddef.h>
#include <stdbool.h>
#include "heap_error.h"

#define MIN_HEAP_CAPACITY 16

typedef enum {
    MIN_HEAP = 0,
    MAX_HEAP = 1
} heap_type_t;

typedef int (*compare_func_t)(const void *a, const void *b);

typedef struct heap {
    void **data;
    size_t size;
    size_t capacity;
    heap_type_t type;
    compare_func_t compare;
} heap_t;

// Core heap operations
heap_t* heap_create(size_t initial_capacity, heap_type_t type, compare_func_t compare);
void heap_destroy(heap_t *heap);

heap_error_t heap_insert(heap_t *heap, void *data);
heap_error_t heap_extract_root(heap_t *heap, void **data);
void* heap_peek(const heap_t *heap);

bool heap_is_empty(const heap_t *heap);
size_t heap_size(const heap_t *heap);
size_t heap_capacity(const heap_t *heap);

// Utility functions
bool heap_validate(const heap_t *heap);
void heap_print(const heap_t *heap, void (*print_func)(const void *));
heap_error_t heap_heapify(heap_t *heap, void **array, size_t size);
heap_error_t heap_sort(void **array, size_t size, compare_func_t compare);

// Memory management (internal functions exposed for testing)
heap_error_t heap_resize(heap_t *heap);
heap_error_t heap_shrink(heap_t *heap);

// Internal heapify functions (exposed for utility functions)
void heapify_down(heap_t *heap, size_t index);
void heapify_up(heap_t *heap, size_t index);

#endif // HEAP_H