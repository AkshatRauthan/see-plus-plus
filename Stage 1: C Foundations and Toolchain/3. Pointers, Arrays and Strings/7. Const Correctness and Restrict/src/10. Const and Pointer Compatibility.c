#include <stdio.h>

int main(void) {
    int normalValue = 10;
    const int constantValue = 20;

    // Pointer to modifiable integer.
    int *normalPtr = &normalValue;

    // Pointer to constant integer.
    const int *constPtr = &normalValue;

    // Adding const qualification is allowed.
    // normalPtr -> constPtr
    constPtr = normalPtr;

    printf("Value through constPtr: %d\n", *constPtr);

    // Modifying through normalPtr is allowed.
    *normalPtr = 15;

    printf("After modification: %d\n", *constPtr);

    // A pointer to const data cannot safely become
    // a pointer to modifiable data.
    // normalPtr = &constantValue; // Compiler error: discards const.

    // This is also invalid.
    // normalPtr = constPtr; // Compiler error: incompatible qualifiers.

    // Both pointers can point to constantValue if their
    // types allow read-only access.
    constPtr = &constantValue;

    printf("\nConstant value through constPtr: %d\n", *constPtr);

    // Modifying through constPtr is prohibited.
    // *constPtr = 30; // Compiler error.

    return 0;
}
