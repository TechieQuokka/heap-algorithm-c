#include "../include/heap.h"
#include <stdlib.h>
#include <string.h>

void heapify_up(heap_t *heap, size_t index);
void heapify_down(heap_t *heap, size_t index);
static void swap_elements(void **data, size_t i, size_t j);
static bool should_swap_with_parent(heap_t *heap, size_t child_index, size_t parent_index);
static size_t find_priority_child(heap_t *heap, size_t parent_index);

heap_t* heap_create(size_t initial_capacity, heap_type_t type, compare_func_t compare) {
    if (initial_capacity < MIN_HEAP_CAPACITY) {
        initial_capacity = MIN_HEAP_CAPACITY;
    }

    if (!compare) {
        return NULL;
    }

    if (type != MIN_HEAP && type != MAX_HEAP) {
        return NULL;
    }

    heap_t *heap = malloc(sizeof(heap_t));
    if (!heap) {
        return NULL;
    }

    heap->data = malloc(initial_capacity * sizeof(void*));
    if (!heap->data) {
        free(heap);
        return NULL;
    }

    heap->size = 0;
    heap->capacity = initial_capacity;
    heap->type = type;
    heap->compare = compare;

    return heap;
}

void heap_destroy(heap_t *heap) {
    if (heap) {
        free(heap->data);
        free(heap);
    }
}

heap_error_t heap_insert(heap_t *heap, void *data) {
    if (!heap || !data) {
        return HEAP_ERROR_NULL_POINTER;
    }

    if (heap->size >= heap->capacity) {
        heap_error_t resize_result = heap_resize(heap);
        if (resize_result != HEAP_SUCCESS) {
            return resize_result;
        }
    }

    heap->data[heap->size] = data;
    heapify_up(heap, heap->size);
    heap->size++;

    return HEAP_SUCCESS;
}

heap_error_t heap_extract_root(heap_t *heap, void **data) {
    if (!heap || !data) {
        return HEAP_ERROR_NULL_POINTER;
    }

    if (heap->size == 0) {
        return HEAP_ERROR_EMPTY_HEAP;
    }

    *data = heap->data[0];

    heap->size--;
    if (heap->size > 0) {
        heap->data[0] = heap->data[heap->size];
        heapify_down(heap, 0);
    }

    if (heap->size < heap->capacity / 4 && heap->capacity > MIN_HEAP_CAPACITY * 2) {
        heap_shrink(heap);
    }

    return HEAP_SUCCESS;
}

void* heap_peek(const heap_t *heap) {
    if (!heap || heap->size == 0) {
        return NULL;
    }
    return heap->data[0];
}

bool heap_is_empty(const heap_t *heap) {
    return !heap || heap->size == 0;
}

size_t heap_size(const heap_t *heap) {
    return heap ? heap->size : 0;
}

size_t heap_capacity(const heap_t *heap) {
    return heap ? heap->capacity : 0;
}

void heapify_up(heap_t *heap, size_t index) {
    if (index == 0) {
        return;
    }

    size_t parent_index = (index - 1) / 2;

    if (should_swap_with_parent(heap, index, parent_index)) {
        swap_elements(heap->data, index, parent_index);
        heapify_up(heap, parent_index);
    }
}

void heapify_down(heap_t *heap, size_t index) {
    size_t priority_child = find_priority_child(heap, index);

    if (priority_child != index) {
        swap_elements(heap->data, index, priority_child);
        heapify_down(heap, priority_child);
    }
}

static void swap_elements(void **data, size_t i, size_t j) {
    void *temp = data[i];
    data[i] = data[j];
    data[j] = temp;
}

static bool should_swap_with_parent(heap_t *heap, size_t child_index, size_t parent_index) {
    int comparison = heap->compare(heap->data[child_index], heap->data[parent_index]);

    if (heap->type == MIN_HEAP) {
        return comparison < 0;
    } else {
        return comparison > 0;
    }
}

static size_t find_priority_child(heap_t *heap, size_t parent_index) {
    size_t left_child = 2 * parent_index + 1;
    size_t right_child = 2 * parent_index + 2;
    size_t priority_index = parent_index;

    if (left_child < heap->size) {
        int comparison = heap->compare(heap->data[left_child], heap->data[priority_index]);
        bool left_has_priority = (heap->type == MIN_HEAP) ? (comparison < 0) : (comparison > 0);

        if (left_has_priority) {
            priority_index = left_child;
        }
    }

    if (right_child < heap->size) {
        int comparison = heap->compare(heap->data[right_child], heap->data[priority_index]);
        bool right_has_priority = (heap->type == MIN_HEAP) ? (comparison < 0) : (comparison > 0);

        if (right_has_priority) {
            priority_index = right_child;
        }
    }

    return priority_index;
}