#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main(void) {
    // --------------------------------------------------
    // 1. Valid Access Through the Correct Pointer Type
    // --------------------------------------------------

    int value = 100;

    int *intPtr = &value;

    // Valid: int object accessed through an int pointer.
    int correctValue = *intPtr;

    printf("Value through int pointer: %d\n", correctValue);

    // --------------------------------------------------
    // 2. Access Through an Incompatible Pointer Type
    // --------------------------------------------------

    float *floatPtr = (float *)&value;

    // Invalid: value is an int object, not a float object.
    // Accessing it through floatPtr violates effective-type/
    // aliasing rules.
    //
    // Expected: Usually compiles; Clang may not warn.
    // Runtime: May print an unexpected value or appear to work.
    // This is undefined behavior; a crash is also possible.
    //
    // float incorrectValue = *floatPtr;
    // printf("Value through float pointer: %f\n", incorrectValue);

    // --------------------------------------------------
    // 3. Valid Byte-Level Access Using unsigned char
    // --------------------------------------------------

    // Character types may inspect the object representation
    // of any object.
    unsigned char *bytePtr = (unsigned char *)&value;

    printf("Object representation of int:");

    for (size_t i = 0; i < sizeof value; i++) {
        printf(" %02X", (unsigned int)bytePtr[i]);
    }

    printf("\n");

    // --------------------------------------------------
    // 4. Incorrect Alignment
    // --------------------------------------------------

    unsigned char buffer[sizeof(int) + 1];

    // buffer is aligned for unsigned char, not necessarily int.
    // Adding one byte may produce an address that is not
    // correctly aligned for an int.
    int *misalignedPtr = (int *)(buffer + 1);

    // Invalid if the resulting address does not meet int alignment.
    //
    // Expected: Usually compiles; may produce an alignment warning
    // on some configurations.
    // Runtime: May crash on strict-alignment architectures or
    // appear to work on architectures that tolerate unaligned access.
    // Dereferencing an improperly aligned pointer is undefined behavior.
    //
    // int misalignedValue = *misalignedPtr;
    // printf("Misaligned value: %d\n", misalignedValue);

    // --------------------------------------------------
    // 5. Correctly Aligned Dynamic Memory
    // --------------------------------------------------

    int *allocatedPtr = malloc(sizeof *allocatedPtr);

    if (allocatedPtr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // malloc provides alignment suitable for ordinary object types.
    *allocatedPtr = 500;

    printf("Dynamically allocated int: %d\n", *allocatedPtr);

    free(allocatedPtr);
    allocatedPtr = NULL;

    // Keep intentionally unused demonstration pointers warning-free.
    (void)floatPtr;
    (void)misalignedPtr;

    return 0;
}
