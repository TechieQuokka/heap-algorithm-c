#include "../include/heap.h"
#include <stdio.h>
#include <stdlib.h>

int int_compare(const void *a, const void *b) {
    int *x = (int*)a;
    int *y = (int*)b;
    return *x - *y;
}

void print_int(const void *data) {
    printf("%d", *(int*)data);
}

int main() {
    printf("=== Integer Heap Example ===\n\n");

    // Create min heap
    heap_t *min_heap = heap_create(10, MIN_HEAP, int_compare);
    if (!min_heap) {
        printf("Failed to create min heap\n");
        return 1;
    }

    printf("Created min heap with capacity: %zu\n", heap_capacity(min_heap));

    // Test data
    int values[] = {15, 10, 20, 8, 25, 3, 12};
    int num_values = sizeof(values) / sizeof(values[0]);

    printf("\nInserting values: ");
    for (int i = 0; i < num_values; i++) {
        printf("%d ", values[i]);
        heap_error_t result = heap_insert(min_heap, &values[i]);
        if (result != HEAP_SUCCESS) {
            printf("\nError inserting %d: %s\n", values[i], heap_error_string(result));
        }
    }
    printf("\n");

    printf("\nHeap after insertions (size: %zu):\n", heap_size(min_heap));
    heap_print(min_heap, print_int);

    printf("\nValidating heap: %s\n", heap_validate(min_heap) ? "Valid" : "Invalid");

    // Test peek
    int *min_val = (int*)heap_peek(min_heap);
    if (min_val) {
        printf("Minimum value (peek): %d\n", *min_val);
    }

    // Extract all elements
    printf("\nExtracting elements in order:\n");
    while (!heap_is_empty(min_heap)) {
        int *extracted;
        heap_error_t result = heap_extract_root(min_heap, (void**)&extracted);
        if (result == HEAP_SUCCESS) {
            printf("Extracted: %d (heap size: %zu)\n", *extracted, heap_size(min_heap));
        } else {
            printf("Error extracting: %s\n", heap_error_string(result));
            break;
        }
    }

    // Create max heap
    printf("\n=== Testing Max Heap ===\n");
    heap_t *max_heap = heap_create(5, MAX_HEAP, int_compare);

    int max_values[] = {5, 2, 8, 1, 9};
    int max_num_values = sizeof(max_values) / sizeof(max_values[0]);

    for (int i = 0; i < max_num_values; i++) {
        heap_insert(max_heap, &max_values[i]);
    }

    printf("Max heap:\n");
    heap_print(max_heap, print_int);

    printf("\nExtracting from max heap:\n");
    while (!heap_is_empty(max_heap)) {
        int *extracted;
        heap_extract_root(max_heap, (void**)&extracted);
        printf("Extracted: %d\n", *extracted);
    }

    // Cleanup
    heap_destroy(min_heap);
    heap_destroy(max_heap);

    printf("\nHeap example completed successfully!\n");
    return 0;
}