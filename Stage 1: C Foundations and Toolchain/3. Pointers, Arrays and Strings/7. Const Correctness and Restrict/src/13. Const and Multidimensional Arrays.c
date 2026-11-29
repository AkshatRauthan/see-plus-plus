#include <stdio.h>

// Accepts a matrix through a pointer to rows of 3 constant integers.
// The function can read the matrix but cannot modify its elements.
static void PrintMatrix(const int matrix[][3], size_t rows) {
    for (size_t row = 0; row < rows; row++) {
        for (size_t col = 0; col < 3; col++) {
            printf("%4d", matrix[row][col]);
        }

        printf("\n");
    }

    // Modifying an element through this parameter is prohibited.
    // matrix[0][0] = 100; // Compiler error.
}

// Accepts a matrix through a pointer to rows of 3 modifiable integers.
static void DoubleMatrix(int matrix[][3], size_t rows) {
    for (size_t row = 0; row < rows; row++) {
        for (size_t col = 0; col < 3; col++) {
            matrix[row][col] *= 2;
        }
    }
}

int main(void) {
    const int fixedMatrix[2][3] = {
        {10, 20, 30},
        {40, 50, 60}
    };

    int matrix[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    printf("Constant matrix:\n");
    PrintMatrix(fixedMatrix, 2);

    printf("\nBefore modification:\n");
    PrintMatrix(matrix, 2);

    // Modify matrix elements through a function.
    DoubleMatrix(matrix, 2);

    printf("\nAfter modification:\n");
    PrintMatrix(matrix, 2);

    // fixedMatrix[0][0] = 100; // Compiler error.

    return 0;
}
