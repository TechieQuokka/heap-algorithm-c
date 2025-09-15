#include "../include/heap.h"
#include <stdlib.h>
#include <string.h>

heap_error_t heap_resize(heap_t *heap) {
    if (!heap) {
        return HEAP_ERROR_NULL_POINTER;
    }

    size_t new_capacity = heap->capacity * 2;
    void **new_data = realloc(heap->data, new_capacity * sizeof(void*));

    if (!new_data) {
        return HEAP_ERROR_MEMORY_ALLOCATION;
    }

    heap->data = new_data;
    heap->capacity = new_capacity;

    return HEAP_SUCCESS;
}

heap_error_t heap_shrink(heap_t *heap) {
    if (!heap) {
        return HEAP_ERROR_NULL_POINTER;
    }

    size_t new_capacity = heap->capacity / 2;
    if (new_capacity < MIN_HEAP_CAPACITY) {
        new_capacity = MIN_HEAP_CAPACITY;
    }

    if (new_capacity >= heap->capacity) {
        return HEAP_SUCCESS;
    }

    void **new_data = realloc(heap->data, new_capacity * sizeof(void*));
    if (!new_data) {
        return HEAP_ERROR_MEMORY_ALLOCATION;
    }

    heap->data = new_data;
    heap->capacity = new_capacity;

    return HEAP_SUCCESS;
}