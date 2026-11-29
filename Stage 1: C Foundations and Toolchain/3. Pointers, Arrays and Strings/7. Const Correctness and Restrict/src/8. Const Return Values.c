#include <stdio.h>

// Returning a const int by value.
// The caller receives its own copy, so top-level const has little benefit.
static const int GetNumber(void) {
    return 42;
}

// Returns a pointer to constant data.
// The caller can read the value but cannot modify it through this pointer.
static const int *GetReadOnlyValue(void) {
    static int value = 100;

    return &value;
}

// Returns a pointer to modifiable data.
// The caller can modify the pointed-to value.
static int *GetMutableValue(void) {
    static int value = 200;

    return &value;
}

int main(void) {
    // Top-level const on the returned int does not prevent this assignment.
    int number = GetNumber();

    printf("Returned number: %d\n", number);

    // Receive a pointer to constant data.
    const int *readOnlyPtr = GetReadOnlyValue();

    printf("\nRead-only pointer return:\n");
    printf("Value: %d\n", *readOnlyPtr);

    // Modifying through readOnlyPtr is prohibited.
    // *readOnlyPtr = 150; // Compiler error.

    // Receive a pointer to modifiable data.
    int *mutablePtr = GetMutableValue();

    printf("\nMutable pointer return:\n");
    printf("Before modification: %d\n", *mutablePtr);

    *mutablePtr = 250;

    printf("After modification: %d\n", *mutablePtr);

    return 0;
}
