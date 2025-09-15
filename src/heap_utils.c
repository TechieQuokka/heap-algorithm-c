#include "../include/heap.h"
#include <stdio.h>
#include <stdlib.h>

static bool validate_heap_property(heap_t *heap, size_t index);

bool heap_validate(const heap_t *heap) {
    if (!heap || !heap->data) {
        return false;
    }

    if (heap->size > heap->capacity) {
        return false;
    }

    if (heap->type != MIN_HEAP && heap->type != MAX_HEAP) {
        return false;
    }

    if (!heap->compare) {
        return false;
    }

    return validate_heap_property((heap_t*)heap, 0);
}

void heap_print(const heap_t *heap, void (*print_func)(const void *)) {
    if (!heap || !print_func) {
        printf("Invalid heap or print function\n");
        return;
    }

    if (heap->size == 0) {
        printf("Empty heap\n");
        return;
    }

    printf("Heap (%s, size: %zu, capacity: %zu):\n",
           heap->type == MIN_HEAP ? "MIN" : "MAX",
           heap->size, heap->capacity);

    for (size_t i = 0; i < heap->size; i++) {
        printf("[%zu]: ", i);
        print_func(heap->data[i]);
        printf("\n");
    }

    printf("\nTree representation:\n");
    size_t level = 0;
    size_t level_size = 1;
    size_t level_count = 0;

    for (size_t i = 0; i < heap->size; i++) {
        if (level_count == 0) {
            printf("Level %zu: ", level);
        }

        print_func(heap->data[i]);
        printf(" ");

        level_count++;
        if (level_count == level_size) {
            printf("\n");
            level++;
            level_size *= 2;
            level_count = 0;
        }
    }

    if (level_count > 0) {
        printf("\n");
    }
}

heap_error_t heap_heapify(heap_t *heap, void **array, size_t size) {
    if (!heap || !array) {
        return HEAP_ERROR_NULL_POINTER;
    }

    if (size == 0) {
        heap->size = 0;
        return HEAP_SUCCESS;
    }

    while (heap->capacity < size) {
        heap_error_t resize_result = heap_resize(heap);
        if (resize_result != HEAP_SUCCESS) {
            return resize_result;
        }
    }

    for (size_t i = 0; i < size; i++) {
        heap->data[i] = array[i];
    }
    heap->size = size;

    for (size_t i = (size - 2) / 2 + 1; i > 0; i--) {
        heapify_down(heap, i - 1);
    }
    if (size > 0) {
        heapify_down(heap, 0);
    }

    return HEAP_SUCCESS;
}

heap_error_t heap_sort(void **array, size_t size, compare_func_t compare) {
    if (!array || !compare) {
        return HEAP_ERROR_NULL_POINTER;
    }

    if (size <= 1) {
        return HEAP_SUCCESS;
    }

    heap_t *temp_heap = heap_create(size, MAX_HEAP, compare);
    if (!temp_heap) {
        return HEAP_ERROR_MEMORY_ALLOCATION;
    }

    heap_error_t result = heap_heapify(temp_heap, array, size);
    if (result != HEAP_SUCCESS) {
        heap_destroy(temp_heap);
        return result;
    }

    for (size_t i = 0; i < size; i++) {
        void *max_element;
        result = heap_extract_root(temp_heap, &max_element);
        if (result != HEAP_SUCCESS) {
            heap_destroy(temp_heap);
            return result;
        }
        array[size - 1 - i] = max_element;
    }

    heap_destroy(temp_heap);
    return HEAP_SUCCESS;
}

static bool validate_heap_property(heap_t *heap, size_t index) {
    if (index >= heap->size) {
        return true;
    }

    size_t left_child = 2 * index + 1;
    size_t right_child = 2 * index + 2;

    if (left_child < heap->size) {
        int comparison = heap->compare(heap->data[index], heap->data[left_child]);
        bool valid_left = (heap->type == MIN_HEAP) ? (comparison <= 0) : (comparison >= 0);

        if (!valid_left) {
            return false;
        }

        if (!validate_heap_property(heap, left_child)) {
            return false;
        }
    }

    if (right_child < heap->size) {
        int comparison = heap->compare(heap->data[index], heap->data[right_child]);
        bool valid_right = (heap->type == MIN_HEAP) ? (comparison <= 0) : (comparison >= 0);

        if (!valid_right) {
            return false;
        }

        if (!validate_heap_property(heap, right_child)) {
            return false;
        }
    }

    return true;
}