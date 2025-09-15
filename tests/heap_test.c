#include "../include/heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

int int_compare(const void *a, const void *b) {
    return (*(int*)a) - (*(int*)b);
}

void print_int(const void *data) {
    printf("%d", *(int*)data);
}

void test_heap_creation() {
    printf("Testing heap creation...\n");

    // Test valid creation
    heap_t *heap = heap_create(16, MIN_HEAP, int_compare);
    assert(heap != NULL);
    assert(heap_size(heap) == 0);
    assert(heap_capacity(heap) == 16);
    assert(heap_is_empty(heap) == true);
    heap_destroy(heap);

    // Test invalid parameters
    heap_t *invalid_heap1 = heap_create(10, MIN_HEAP, NULL);
    assert(invalid_heap1 == NULL);

    heap_t *invalid_heap2 = heap_create(10, 999, int_compare);
    assert(invalid_heap2 == NULL);

    printf("✓ Heap creation tests passed\n");
}

void test_heap_insertion() {
    printf("Testing heap insertion...\n");

    heap_t *heap = heap_create(4, MIN_HEAP, int_compare);
    int values[] = {10, 5, 15, 3, 20, 1};
    int num_values = sizeof(values) / sizeof(values[0]);

    // Test insertion
    for (int i = 0; i < num_values; i++) {
        heap_error_t result = heap_insert(heap, &values[i]);
        assert(result == HEAP_SUCCESS);
        assert(heap_size(heap) == i + 1);
    }

    // Verify heap property
    assert(heap_validate(heap) == true);

    // Test null parameter
    assert(heap_insert(NULL, &values[0]) == HEAP_ERROR_NULL_POINTER);
    assert(heap_insert(heap, NULL) == HEAP_ERROR_NULL_POINTER);

    heap_destroy(heap);
    printf("✓ Heap insertion tests passed\n");
}

void test_heap_extraction() {
    printf("Testing heap extraction...\n");

    heap_t *heap = heap_create(10, MIN_HEAP, int_compare);
    int values[] = {15, 10, 20, 8, 25, 3, 12};
    int num_values = sizeof(values) / sizeof(values[0]);

    // Insert values
    for (int i = 0; i < num_values; i++) {
        heap_insert(heap, &values[i]);
    }

    // Extract all values and verify they come out in sorted order
    int *prev = NULL;
    while (!heap_is_empty(heap)) {
        int *current;
        heap_error_t result = heap_extract_root(heap, (void**)&current);
        assert(result == HEAP_SUCCESS);

        if (prev != NULL) {
            assert(*current >= *prev);
        }
        prev = current;
    }

    // Test extraction from empty heap
    int *dummy;
    assert(heap_extract_root(heap, (void**)&dummy) == HEAP_ERROR_EMPTY_HEAP);

    // Test null parameters
    assert(heap_extract_root(NULL, (void**)&dummy) == HEAP_ERROR_NULL_POINTER);
    assert(heap_extract_root(heap, NULL) == HEAP_ERROR_NULL_POINTER);

    heap_destroy(heap);
    printf("✓ Heap extraction tests passed\n");
}

void test_heap_peek() {
    printf("Testing heap peek...\n");

    heap_t *heap = heap_create(10, MIN_HEAP, int_compare);

    // Test peek on empty heap
    assert(heap_peek(heap) == NULL);

    int values[] = {15, 10, 20, 8, 25, 3, 12};
    int num_values = sizeof(values) / sizeof(values[0]);

    // Insert values and test peek
    for (int i = 0; i < num_values; i++) {
        heap_insert(heap, &values[i]);
        int *min_val = (int*)heap_peek(heap);
        assert(min_val != NULL);

        // Find actual minimum in inserted values so far
        int actual_min = values[0];
        for (int j = 1; j <= i; j++) {
            if (values[j] < actual_min) {
                actual_min = values[j];
            }
        }
        assert(*min_val == actual_min);
    }

    // Test null parameter
    assert(heap_peek(NULL) == NULL);

    heap_destroy(heap);
    printf("✓ Heap peek tests passed\n");
}

void test_max_heap() {
    printf("Testing max heap...\n");

    heap_t *heap = heap_create(10, MAX_HEAP, int_compare);
    int values[] = {5, 2, 8, 1, 9, 3};
    int num_values = sizeof(values) / sizeof(values[0]);

    // Insert values
    for (int i = 0; i < num_values; i++) {
        heap_insert(heap, &values[i]);
    }

    // Verify heap property
    assert(heap_validate(heap) == true);

    // Extract all values - should come out in descending order
    int *prev = NULL;
    while (!heap_is_empty(heap)) {
        int *current;
        heap_extract_root(heap, (void**)&current);

        if (prev != NULL) {
            assert(*current <= *prev);
        }
        prev = current;
    }

    heap_destroy(heap);
    printf("✓ Max heap tests passed\n");
}

void test_memory_management() {
    printf("Testing memory management...\n");

    heap_t *heap = heap_create(2, MIN_HEAP, int_compare);
    assert(heap_capacity(heap) == 16); // Should be adjusted to MIN_HEAP_CAPACITY

    // Test automatic resizing by inserting many elements
    int num_elements = 50;
    int *values = malloc(num_elements * sizeof(int));

    for (int i = 0; i < num_elements; i++) {
        values[i] = rand() % 100;
        heap_insert(heap, &values[i]);
    }

    assert(heap_size(heap) == num_elements);
    assert(heap_capacity(heap) >= num_elements);
    assert(heap_validate(heap) == true);

    // Extract most elements to test shrinking
    for (int i = 0; i < num_elements - 5; i++) {
        int *dummy;
        heap_extract_root(heap, (void**)&dummy);
    }

    assert(heap_size(heap) == 5);
    assert(heap_validate(heap) == true);

    free(values);
    heap_destroy(heap);
    printf("✓ Memory management tests passed\n");
}

void test_heap_sort() {
    printf("Testing heap sort...\n");

    int values[] = {64, 34, 25, 12, 22, 11, 90, 5};
    int num_values = sizeof(values) / sizeof(values[0]);
    int expected[] = {5, 11, 12, 22, 25, 34, 64, 90};

    void **sort_array = malloc(num_values * sizeof(void*));
    for (int i = 0; i < num_values; i++) {
        sort_array[i] = &values[i];
    }

    heap_error_t result = heap_sort(sort_array, num_values, int_compare);
    assert(result == HEAP_SUCCESS);

    // Verify sorted order
    for (int i = 0; i < num_values; i++) {
        assert(*(int*)sort_array[i] == expected[i]);
    }

    // Test null parameters
    assert(heap_sort(NULL, num_values, int_compare) == HEAP_ERROR_NULL_POINTER);
    assert(heap_sort(sort_array, num_values, NULL) == HEAP_ERROR_NULL_POINTER);

    free(sort_array);
    printf("✓ Heap sort tests passed\n");
}

int main() {
    printf("=== Running Heap Tests ===\n\n");

    test_heap_creation();
    test_heap_insertion();
    test_heap_extraction();
    test_heap_peek();
    test_max_heap();
    test_memory_management();
    test_heap_sort();

    printf("\n✅ All tests passed successfully!\n");
    return 0;
}