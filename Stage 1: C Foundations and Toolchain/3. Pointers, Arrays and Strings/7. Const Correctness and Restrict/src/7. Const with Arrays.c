#include <stdio.h>
#include <stddef.h>

// Accepts an array through a pointer to constant elements.
// The function can read the elements but cannot modify them.
static void PrintArray(const int *array, size_t length) {
    printf("Array: ");

    for (size_t i = 0; i < length; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");

    // Modifying elements through this pointer is prohibited.
    // array[0] = 100; // Compiler error.
}

// Accepts an array through a pointer to modifiable elements.
static void DoubleArray(int *array, size_t length) {
    for (size_t i = 0; i < length; i++) {
        array[i] *= 2;
    }
}

int main(void) {
    // A const array cannot have its elements modified.
    const int fixedNumbers[] = {10, 20, 30, 40, 50};

    // Calculate the number of elements while the array is still an array.
    size_t fixedLength = sizeof(fixedNumbers) / sizeof(fixedNumbers[0]);

    printf("Constant array:\n");
    PrintArray(fixedNumbers, fixedLength);

    // fixedNumbers[0] = 100; // Compiler error.

    // A modifiable array can be passed to a function that only reads it.
    int numbers[] = {1, 2, 3, 4, 5};

    size_t length = sizeof(numbers) / sizeof(numbers[0]);

    printf("\nBefore modification:\n");
    PrintArray(numbers, length);

    // Modify the original array through a non-const pointer.
    DoubleArray(numbers, length);

    printf("\nAfter modification:\n");
    PrintArray(numbers, length);

    return 0;
}
