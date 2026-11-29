#include <stdio.h>
#include <stdlib.h>

// --------------------------------------------------
// 1. AddressSanitizer: Heap Buffer Overflow
// --------------------------------------------------

void DemonstrateHeapBufferOverflow(void) {
    int *ptr = malloc(3 * sizeof *ptr);

    if (ptr == NULL) {
        printf("Allocation failed.\n");
        return;
    }

    ptr[0] = 10;
    ptr[1] = 20;
    ptr[2] = 30;

    printf("Last valid element: %d\n", ptr[2]);

    // Invalid: index 3 is outside the allocated array.
    // Expected: ASan reports heap-buffer-overflow.
    // Without ASan: May print garbage, corrupt memory, or crash.
    //
    ptr[3] = 40;

    free(ptr);
}

// --------------------------------------------------
// 2. AddressSanitizer: Use After Free
// --------------------------------------------------

void DemonstrateUseAfterFree(void) {
    int *ptr = malloc(sizeof *ptr);

    if (ptr == NULL) {
        printf("Allocation failed.\n");
        return;
    }

    *ptr = 100;

    free(ptr);

    // Invalid: the allocation has already been released.
    // Expected: ASan reports heap-use-after-free.
    // Without ASan: May print the old value, garbage, or crash.
    //
    int value = *ptr;
    printf("Value after free: %d\n", value);

    ptr = NULL;
}

// --------------------------------------------------
// 3. UndefinedBehaviorSanitizer: Signed Integer Overflow
// --------------------------------------------------

void DemonstrateSignedOverflow(void) {
    int value = 2147483647;

    // Signed integer overflow is undefined behavior.
    // Expected: UBSan reports signed integer overflow.
    //
    value = value + 1;
    printf("Overflowed value: %d\n", value);

    printf("Maximum int value: %d\n", value);
}

// --------------------------------------------------
// 4. MemorySanitizer: Uninitialized Memory
// --------------------------------------------------

void DemonstrateUninitializedRead(void) {
    int *ptr = malloc(sizeof *ptr);

    if (ptr == NULL) {
        printf("Allocation failed.\n");
        return;
    }

    // malloc does not initialize the allocated memory.
    // Expected: MSan reports use-of-uninitialized-value.
    // ASan alone generally does not detect this error.
    //
    int value = *ptr;
    printf("Uninitialized value: %d\n", value);

    // Initialize before reading.
    *ptr = 200;

    printf("Initialized value: %d\n", *ptr);

    free(ptr);
}

// --------------------------------------------------
// 5. LeakSanitizer: Memory Leak
// --------------------------------------------------

void DemonstrateMemoryLeak(void) {
    int *ptr = malloc(5 * sizeof *ptr);

    if (ptr == NULL) {
        printf("Allocation failed.\n");
        return;
    }

    ptr[0] = 10;

    printf("Allocated value: %d\n", ptr[0]);

    // Intentional leak for sanitizer demonstration.
    // Expected: LeakSanitizer reports the unreleased allocation.
    //
    free(ptr);

    // Prevent an unused-variable warning without releasing memory.
    (void)ptr;
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------

int main(void) {
    printf("1. AddressSanitizer demonstration\n");
    DemonstrateHeapBufferOverflow();

    printf("\n2. Use-after-free demonstration\n");
    DemonstrateUseAfterFree();

    printf("\n3. UndefinedBehaviorSanitizer demonstration\n");
    DemonstrateSignedOverflow();

    printf("\n4. MemorySanitizer demonstration\n");
    DemonstrateUninitializedRead();

    printf("\n5. LeakSanitizer demonstration\n");
    DemonstrateMemoryLeak();

    return 0;
}