#include <stdio.h>

// The function can read array elements but cannot modify them.
static void PrintArray(const int *array, size_t length) {
    printf("Array elements: ");

    for (size_t i = 0; i < length; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");

    // Modifying an element through array is not allowed.
    // array[0] = 100; // Compiler error.
}

// This function is allowed to modify array elements.
static void ModifyArray(int *array, size_t length) {
    for (size_t i = 0; i < length; i++) {
        array[i] *= 2;
    }
}

int main(void) {
    int numbers[] = {10, 20, 30, 40, 50};

    size_t length = sizeof(numbers) / sizeof(numbers[0]);

    printf("Before modification:\n");
    PrintArray(numbers, length);

    // Pass the array to a function that modifies its elements.
    ModifyArray(numbers, length);

    printf("\nAfter modification:\n");
    PrintArray(numbers, length);

    return 0;
}
