#ifndef HEAP_ERROR_H
#define HEAP_ERROR_H

typedef enum {
    HEAP_SUCCESS = 0,
    HEAP_ERROR_NULL_POINTER,
    HEAP_ERROR_INVALID_SIZE,
    HEAP_ERROR_MEMORY_ALLOCATION,
    HEAP_ERROR_EMPTY_HEAP,
    HEAP_ERROR_FULL_HEAP,
    HEAP_ERROR_INVALID_TYPE
} heap_error_t;

const char* heap_error_string(heap_error_t error);

#endif // HEAP_ERROR_H