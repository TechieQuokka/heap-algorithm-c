#include "../include/heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int string_compare(const void *a, const void *b) {
    return strcmp(*(char**)a, *(char**)b);
}

void print_string(const void *data) {
    printf("\"%s\"", *(char**)data);
}

int main() {
    printf("=== String Heap Example ===\n\n");

    heap_t *string_heap = heap_create(8, MIN_HEAP, string_compare);
    if (!string_heap) {
        printf("Failed to create string heap\n");
        return 1;
    }

    char *words[] = {
        "banana", "apple", "cherry", "date", "elderberry", "fig", "grape"
    };
    int num_words = sizeof(words) / sizeof(words[0]);

    printf("Inserting words: ");
    for (int i = 0; i < num_words; i++) {
        printf("\"%s\" ", words[i]);
        heap_insert(string_heap, &words[i]);
    }
    printf("\n\n");

    printf("String heap (alphabetical order - min heap):\n");
    heap_print(string_heap, print_string);

    printf("\nExtracting strings in alphabetical order:\n");
    int count = 1;
    while (!heap_is_empty(string_heap)) {
        char **word;
        heap_extract_root(string_heap, (void**)&word);
        printf("%d. %s\n", count++, *word);
    }

    // Test heap sort
    printf("\n=== Testing Heap Sort ===\n");
    char *unsorted[] = {"zebra", "apple", "banana", "cherry", "ant"};
    int sort_count = sizeof(unsorted) / sizeof(unsorted[0]);

    void **sort_array = malloc(sort_count * sizeof(void*));
    for (int i = 0; i < sort_count; i++) {
        sort_array[i] = &unsorted[i];
    }

    printf("Before sorting: ");
    for (int i = 0; i < sort_count; i++) {
        printf("\"%s\" ", *(char**)sort_array[i]);
    }
    printf("\n");

    heap_error_t result = heap_sort(sort_array, sort_count, string_compare);
    if (result == HEAP_SUCCESS) {
        printf("After heap sort: ");
        for (int i = 0; i < sort_count; i++) {
            printf("\"%s\" ", *(char**)sort_array[i]);
        }
        printf("\n");
    } else {
        printf("Heap sort failed: %s\n", heap_error_string(result));
    }

    free(sort_array);
    heap_destroy(string_heap);

    printf("\nString heap example completed successfully!\n");
    return 0;
}