#include "../include/heap_error.h"

const char* heap_error_string(heap_error_t error) {
    switch (error) {
        case HEAP_SUCCESS:
            return "Success";
        case HEAP_ERROR_NULL_POINTER:
            return "Null pointer error";
        case HEAP_ERROR_INVALID_SIZE:
            return "Invalid size error";
        case HEAP_ERROR_MEMORY_ALLOCATION:
            return "Memory allocation error";
        case HEAP_ERROR_EMPTY_HEAP:
            return "Empty heap error";
        case HEAP_ERROR_FULL_HEAP:
            return "Full heap error";
        case HEAP_ERROR_INVALID_TYPE:
            return "Invalid heap type error";
        default:
            return "Unknown error";
    }
}