#include <stdio.h>
#include <stdlib.h>

// --------------------------------------------------
// Example 1: Memory Leak by Losing the Pointer
// --------------------------------------------------

void DemonstrateLostPointer(void) {
    int *ptr = malloc(sizeof *ptr);

    if (ptr == NULL) {
        printf("Allocation failed.\n");
        return;
    }

    *ptr = 100;

    printf("Allocated value: %d\n", *ptr);

    // Overwriting the only pointer to this allocation.
    // The allocated memory can no longer be accessed or freed.
    // Expected: Compiles successfully; no immediate crash.
    // Valgrind/LeakSanitizer should report a memory leak.
    ptr = NULL;
}

// --------------------------------------------------
// Example 2: Memory Leak by Returning Without free()
// --------------------------------------------------

void DemonstrateEarlyReturn(void) {
    int *ptr = malloc(5 * sizeof *ptr);

    if (ptr == NULL) {
        printf("Allocation failed.\n");
        return;
    }

    printf("Allocated memory for 5 integers.\n");

    // Simulate an early exit from an operation.
    // Expected: Compiles successfully; allocation is leaked.
    // LeakSanitizer should report the unreleased allocation.
    return;

    // This free() is never reached.
    // free(ptr);
}

// --------------------------------------------------
// Example 3: Correct Memory Management
// --------------------------------------------------

void DemonstrateCorrectCleanup(void) {
    int *ptr = malloc(3 * sizeof *ptr);

    if (ptr == NULL) {
        printf("Allocation failed.\n");
        return;
    }

    // Initialize allocated elements.
    ptr[0] = 10;
    ptr[1] = 20;
    ptr[2] = 30;

    printf("Values: %d, %d, %d\n", ptr[0], ptr[1], ptr[2]);

    // Release the allocation before losing the pointer.
    free(ptr);
    ptr = NULL;

    printf("Memory released successfully.\n");
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------

int main(void) {
    printf("Example 1: Lost pointer\n");
    DemonstrateLostPointer();

    printf("\nExample 2: Early return\n");
    DemonstrateEarlyReturn();

    printf("\nExample 3: Correct cleanup\n");
    DemonstrateCorrectCleanup();

    return 0;
}
