#include <stdio.h>
#include <stddef.h>

/*
 * PRACTICAL GUIDELINES FOR CONST AND RESTRICT
 *
 * This file consolidates practical rules for using const and restrict
 * when designing functions, working with pointers, and handling arrays.
 */

// ---------------------------------------------------------
// 1. Use const when a function should only read data.
// ---------------------------------------------------------

void PrintArray(const int *array, size_t length) {
    // The function can read elements but cannot modify them
    // through this pointer.
    for (size_t i = 0; i < length; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");
}

// ---------------------------------------------------------
// 2. Use restrict when the access contract permits it.
// ---------------------------------------------------------

void AddArrays(
    const int *restrict a,
    const int *restrict b,
    int *restrict result,
    size_t length
) {
    // The caller provides buffers whose usage satisfies the
    // restrict contract for this operation.
    for (size_t i = 0; i < length; i++) {
        result[i] = a[i] + b[i];
    }
}

// ---------------------------------------------------------
// 3. Use const and restrict together when appropriate.
// ---------------------------------------------------------

void ScaleArray(
    const int *restrict input,
    int *restrict output,
    size_t length,
    int multiplier
) {
    // input is read-only through this pointer.
    // output is written through its restricted association.
    for (size_t i = 0; i < length; i++) {
        output[i] = input[i] * multiplier;
    }
}

// ---------------------------------------------------------
// 4. Avoid restrict when overlapping access is intentional.
// ---------------------------------------------------------

void SwapValues(int *a, int *b) {
    // These pointers are not restricted.
    // The function can safely handle a == b.
    int temporary = *a;
    *a = *b;
    *b = temporary;
}

// ---------------------------------------------------------
// 5. Use const pointers for read-only string APIs.
// ---------------------------------------------------------

void PrintMessage(const char *message) {
    // The string is read without modifying its characters.
    printf("%s\n", message);
}

int main(void) {
    int values[] = {10, 20, 30, 40, 50};
    int first[] = {1, 2, 3, 4, 5};
    int second[] = {5, 4, 3, 2, 1};
    int result[5] = {0};
    int scaled[5] = {0};

    // Guideline 1: pass read-only data using const.
    printf("Original values: ");
    PrintArray(values, 5);

    // Guideline 2: use restrict for suitable buffer operations.
    AddArrays(first, second, result, 5);

    printf("Added arrays:   ");
    PrintArray(result, 5);

    // Guideline 3: combine const and restrict when appropriate.
    ScaleArray(values, scaled, 5, 3);

    printf("Scaled values:  ");
    PrintArray(scaled, 5);

    // Guideline 4: ordinary pointers when aliasing is allowed.
    int number = 100;
    SwapValues(&number, &number);

    printf("Self swap: %d\n", number);

    // Guideline 5: use const for read-only strings.
    PrintMessage("Const and restrict guidelines complete.");

    return 0;
}
