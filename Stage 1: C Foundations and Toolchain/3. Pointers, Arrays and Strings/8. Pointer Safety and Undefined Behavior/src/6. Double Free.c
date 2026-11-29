#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // Allocate memory for an integer on the heap.
    int *ptr = malloc(sizeof *ptr);

    // Check whether allocation succeeded.
    if (ptr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // Store a value in the allocated memory.
    *ptr = 100;

    printf("Allocated value: %d\n", *ptr);

    // Release the allocated memory.
    free(ptr);
    printf("First free completed.\n");

    // ptr is now dangling because its allocation was released.
    // Calling free(ptr) again is undefined behavior.

    // --------------------------------------------------
    // DOUBLE FREE
    // --------------------------------------------------

    // Expected: May abort with a runtime error such as
    // "double free detected", or crash.
    // AddressSanitizer should detect this as double-free.
    // free(ptr);

    // Reset ptr to NULL after releasing the allocation.
    // free(NULL) is safe and does nothing.
    ptr = NULL;

    // Safe: freeing a null pointer has no effect.
    free(ptr);

    printf("NULL pointer freed safely.\n");

    return 0;
}
