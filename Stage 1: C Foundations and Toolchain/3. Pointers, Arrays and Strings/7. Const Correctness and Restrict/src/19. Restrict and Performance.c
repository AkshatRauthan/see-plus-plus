#include <stdio.h>
#include <stddef.h>
#include <time.h>

#define ARRAY_SIZE 1000000

// Without restrict, the compiler must account for possible overlap
// between the input and output pointers.
void AddWithoutRestrict(
    const int *a,
    const int *b,
    int *result,
    size_t length
) {
    for (size_t i = 0; i < length; i++) {
        result[i] = a[i] + b[i];
    }
}

// With restrict, the programmer provides a memory-access contract
// that may allow the compiler to optimize this loop more aggressively.
void AddWithRestrict(
    const int *restrict a,
    const int *restrict b,
    int *restrict result,
    size_t length
) {
    for (size_t i = 0; i < length; i++) {
        result[i] = a[i] + b[i];
    }
}

int main(void) {
    static int a[ARRAY_SIZE];
    static int b[ARRAY_SIZE];
    static int result[ARRAY_SIZE];

    // Initialize the arrays before measuring the operations.
    for (size_t i = 0; i < ARRAY_SIZE; i++) {
        a[i] = (int)i;
        b[i] = (int)i * 2;
    }

    clock_t start = clock();

    AddWithoutRestrict(a, b, result, ARRAY_SIZE);

    clock_t end = clock();
    double withoutRestrict = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();

    AddWithRestrict(a, b, result, ARRAY_SIZE);

    end = clock();
    double withRestrict = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Without restrict: %.6f seconds\n", withoutRestrict);
    printf("With restrict:    %.6f seconds\n", withRestrict);

    // Read a result so the program visibly verifies the calculation.
    printf("Last result: %d\n", result[ARRAY_SIZE - 1]);

    return 0;
}