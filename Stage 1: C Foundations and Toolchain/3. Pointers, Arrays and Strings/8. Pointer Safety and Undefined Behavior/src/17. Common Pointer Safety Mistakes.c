#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --------------------------------------------------
// 1. Dereferencing a NULL Pointer
// --------------------------------------------------

void DemonstrateNullPointer(void) {
    int *ptr = NULL;

    // Expected: Compiles; Clang may warn about the NULL dereference.
    // Runtime: Undefined behavior. May crash with a segmentation fault.
    //
    int value = *ptr;

    // Correct: Check before dereferencing.
    if (ptr == NULL) {
        printf("NULL pointer detected.\n");
    }
}

// --------------------------------------------------
// 2. Using an Uninitialized Pointer
// --------------------------------------------------

void DemonstrateUninitializedPointer(void) {
    int *ptr;

    // Expected: Clang may warn about using an uninitialized variable.
    // Runtime: Undefined behavior; may crash or behave unpredictably.
    //
    int value = *ptr;

    // int value = 100;
    ptr = &value;

    int validValue = *ptr;
    printf("Initialized pointer value: %d\n", validValue);
}

// --------------------------------------------------
// 3. Returning the Address of a Local Variable
// --------------------------------------------------

int *DemonstrateDanglingPointer(void) {
    int local = 200;

    // Expected: Clang generally warns with -Wreturn-stack-address.
    // Runtime: Dereferencing the returned pointer is undefined behavior.
    return &local;
}

// --------------------------------------------------
// 4. Accessing Memory After free()
// --------------------------------------------------

void DemonstrateUseAfterFree(void) {
    int *ptr = malloc(sizeof *ptr);

    if (ptr == NULL) {
        return;
    }

    *ptr = 300;

    free(ptr);

    // Expected: Compiles; ASan reports heap-use-after-free if executed.
    // Without ASan: May print garbage, appear to work, or crash.
    //
    int value = *ptr;

    // Correct: Reset the pointer after releasing its allocation.
    ptr = NULL;
}

// --------------------------------------------------
// 5. Freeing Memory Twice
// --------------------------------------------------

void DemonstrateDoubleFree(void) {
    int *ptr = malloc(sizeof *ptr);

    if (ptr == NULL) {
        return;
    }

    *ptr = 400;

    free(ptr);

    // Expected: Compiles; ASan reports double-free if executed.
    // Without ASan: The allocator may abort the program or crash.
    //
    free(ptr);

    ptr = NULL;

    // Safe: free(NULL) does nothing.
    free(ptr);
}

// --------------------------------------------------
// 6. Accessing an Array Outside Its Bounds
// --------------------------------------------------

void DemonstrateOutOfBoundsAccess(void) {
    int numbers[3] = {10, 20, 30};

    int validValue = numbers[2];
    printf("Last valid element: %d\n", validValue);

    // Expected: Usually compiles without a diagnostic.
    // Runtime: Undefined behavior; ASan can report stack-buffer-overflow.
    //
    int invalidValue = numbers[3];
}

// --------------------------------------------------
// 7. Writing Beyond a String Buffer
// --------------------------------------------------

void DemonstrateStringOverflow(void) {
    char buffer[5];

    // "Hello" requires 6 bytes, including '\0'.
    // Expected: Clang may warn about the overflow.
    // Runtime: Undefined behavior; ASan can report stack-buffer-overflow.
    //
    strcpy(buffer, "Hello");

    // Correct: snprintf limits the number of written bytes.
    int written = snprintf(buffer, sizeof buffer, "%s", "Hello");

    printf("Stored string: %s\n", buffer);
    printf("Required characters: %d\n", written);
}

// --------------------------------------------------
// 8. Losing an Allocation Without Freeing It
// --------------------------------------------------

void DemonstrateMemoryLeak(void) {
    int *ptr = malloc(sizeof *ptr);

    if (ptr == NULL) {
        return;
    }

    *ptr = 500;

    // Expected: Compiles; LeakSanitizer can report the leaked allocation.
    // No immediate crash is required.
    //
    ptr = NULL;

    // Correct: Release the allocation before losing its address.
    free(ptr);
    ptr = NULL;
}

// --------------------------------------------------
// 9. Incorrect Pointer Type Access
// --------------------------------------------------

void DemonstrateIncorrectTypeAccess(void) {
    int number = 600;

    // Expected: Usually compiles without a diagnostic.
    // Runtime: Undefined behavior due to incompatible type access.
    //
    float *ptr = (float *)&number;
    float value = *ptr;

    // Correct: Access the object's representation through a character pointer.
    const unsigned char *bytes = (const unsigned char *)&number;

    printf("First byte of number: 0x%02X\n", (unsigned int)bytes[0]);
}

// --------------------------------------------------
// 10. Incorrect Pointer Arithmetic
// --------------------------------------------------

void DemonstratePointerArithmetic(void) {
    int numbers[3] = {10, 20, 30};

    int *ptr = numbers;

    // Valid: Move to the next array element.
    ptr++;

    int secondValue = *ptr;
    printf("Second element: %d\n", secondValue);

    // Expected: Usually compiles without a diagnostic.
    // Forming a pointer beyond one-past-the-end is undefined behavior.
    //
    int *invalidPtr = numbers + 4;
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------

int main(void) {
    printf("1. NULL pointer\n");
    DemonstrateNullPointer();

    printf("\n2. Uninitialized pointer\n");
    DemonstrateUninitializedPointer();

    printf("\n3. Dangling pointer\n");

    // The function returns an invalid pointer, but we do not dereference it.
    int *danglingPtr = DemonstrateDanglingPointer();
    (void)danglingPtr;

    printf("Dangling pointer example completed without dereferencing it.\n");

    printf("\n4. Use after free\n");
    DemonstrateUseAfterFree();

    printf("\n5. Double free\n");
    DemonstrateDoubleFree();

    printf("\n6. Out of bounds access\n");
    DemonstrateOutOfBoundsAccess();

    printf("\n7. String buffer safety\n");
    DemonstrateStringOverflow();

    printf("\n8. Memory leaks\n");
    DemonstrateMemoryLeak();

    printf("\n9. Incorrect pointer type access\n");
    DemonstrateIncorrectTypeAccess();

    printf("\n10. Pointer arithmetic\n");
    DemonstratePointerArithmetic();

    return 0;
}
