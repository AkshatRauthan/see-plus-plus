#include <stdio.h>

// restrict tells the compiler that, for this operation,
// the accessed objects follow the restrict association rules.
void AddArrays(
    const int *restrict a,
    const int *restrict b,
    int *restrict result,
    size_t length
) {
    // Read corresponding elements and store their sums.
    for (size_t i = 0; i < length; i++) {
        result[i] = a[i] + b[i];
    }
}

int main(void) {
    int first[] = {10, 20, 30, 40, 50};
    int second[] = {1, 2, 3, 4, 5};
    int result[5];

    // Each array occupies its own storage, so the accesses
    // satisfy the intended non-overlapping usage contract.
    AddArrays(first, second, result, 5);

    printf("Array 1: ");
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", first[i]);
    }

    printf("\nArray 2: ");
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", second[i]);
    }

    printf("\nResult:  ");
    for (size_t i = 0; i < 5; i++) {
        printf("%d ", result[i]);
    }

    printf("\n");

    return 0;
}
