#include <stdio.h>
#include <stddef.h>

int main(void) {
    int numbers[] = {10, 20, 30, 40, 50};

    int *ptr = numbers;

    // --------------------------------------------------
    // 1. Valid Pointer Arithmetic
    // --------------------------------------------------

    // Move forward within the array.
    int secondElement = *(ptr + 1);
    int fourthElement = *(ptr + 3);

    printf("Second element (numbers[1]): %d\n", secondElement);
    printf("Fourth element (numbers[3]): %d\n", fourthElement);

    // Move exactly one position past the array.
    int *end = ptr + 5;

    // Valid: subtracting pointers within the same array.
    ptrdiff_t distance = end - ptr;

    printf("Distance from beginning to end: %td elements\n", distance);

    // --------------------------------------------------
    // 2. Dereferencing One-Past-the-End Pointer
    // --------------------------------------------------

    // The one-past-the-end pointer can be formed,
    // but it cannot be dereferenced.
    //
    // Expected: Compiles; may print garbage, appear to work,
    // or crash with a segmentation fault.
    // Undefined behavior is not guaranteed to cause a crash.
    //
    // int beyondValue = *end;
    // printf("One-past-the-end value: %d\n", beyondValue);

    // --------------------------------------------------
    // 3. Pointer Arithmetic Beyond Array Boundaries
    // --------------------------------------------------

    // Moving beyond the one-past-the-end position is invalid.
    //
    // Expected: Compiles; no diagnostic is required.
    // Undefined behavior occurs when this pointer is formed.
    //
    // int *invalidForward = ptr + 6;

    // Moving before the beginning of the array is also invalid.
    //
    // Expected: Compiles; no diagnostic is required.
    // Undefined behavior occurs when this pointer is formed.
    //
    // int *invalidBackward = ptr - 1;

    // --------------------------------------------------
    // 4. Subtracting Unrelated Pointers
    // --------------------------------------------------

    int firstArray[] = {1, 2, 3};
    int secondArray[] = {4, 5, 6};

    int *firstPtr = &firstArray[0];
    int *secondPtr = &secondArray[0];

    // Pointer subtraction is only defined for pointers
    // into the same array object (or one past its end).
    //
    // Expected: Compiles; no diagnostic is required.
    // Runtime result is undefined, not a predictable distance.
    //
    // ptrdiff_t invalidDistance = secondPtr - firstPtr;
    // printf("Distance between unrelated arrays: %td\n",
    //        invalidDistance);

    // --------------------------------------------------
    // 5. Pointer Arithmetic with Different Types
    // --------------------------------------------------

    double decimal = 3.14;
    double *doublePtr = &decimal;

    // Pointer arithmetic scales according to the pointed-to type.
    // doublePtr + 1 advances by sizeof(double) bytes.
    double *nextDouble = doublePtr + 1;

    // This pointer can be formed only if doublePtr belongs to
    // an array containing at least two double elements.
    // Here decimal is a single object, so doublePtr + 1 is
    // a valid one-past-the-end pointer.

    printf("Size of int: %zu bytes\n", sizeof(int));
    printf("Size of double: %zu bytes\n", sizeof(double));

    // Do not dereference nextDouble.
    // Expected: If dereferenced, undefined behavior.
    // May print garbage or crash.

    (void)nextDouble;
    (void)secondPtr;
    (void)firstPtr;

    return 0;
}
