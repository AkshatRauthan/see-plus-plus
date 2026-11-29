#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // --------------------------------------------------
    // 1. Uninitialized Automatic Variable
    // --------------------------------------------------

    int value;

    // value has not been initialized.
    //
    // Expected: Usually compiles without an error.
    // Clang may warn: variable 'value' is uninitialized.
    // Runtime: May print an unpredictable value or exhibit
    // undefined behavior. No particular result is guaranteed.
    //
    // printf("Uninitialized value: %d\n", value);

    // --------------------------------------------------
    // 2. Initialized Automatic Variable
    // --------------------------------------------------

    int initializedValue = 100;

    // Safe: initialized before reading.
    printf("Initialized value: %d\n", initializedValue);

    // --------------------------------------------------
    // 3. Uninitialized Dynamically Allocated Memory
    // --------------------------------------------------

    int *heapMemory = malloc(3 * sizeof *heapMemory);

    if (heapMemory == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // malloc() allocates memory but does not initialize it.
    //
    // Expected: Reading these elements produces indeterminate
    // values. ASan generally does not detect uninitialized reads;
    // MemorySanitizer can detect many such cases.
    //
    // int firstValue = heapMemory[0];
    // printf("Uninitialized heap value: %d\n", firstValue);

    // Initialize the allocated elements before reading them.
    heapMemory[0] = 10;
    heapMemory[1] = 20;
    heapMemory[2] = 30;

    printf("Initialized heap values: %d, %d, %d\n",
           heapMemory[0], heapMemory[1], heapMemory[2]);

    free(heapMemory);
    heapMemory = NULL;

    // --------------------------------------------------
    // 4. Zero-Initialized Dynamically Allocated Memory
    // --------------------------------------------------

    int *zeroMemory = calloc(3, sizeof *zeroMemory);

    if (zeroMemory == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // calloc() initializes all allocated bytes to zero.
    printf("calloc values: %d, %d, %d\n",
           zeroMemory[0], zeroMemory[1], zeroMemory[2]);

    free(zeroMemory);
    zeroMemory = NULL;

    return 0;
}
