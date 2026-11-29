#include <stdio.h>
#include <stdlib.h>

// --------------------------------------------------
// 1. Null Pointer Validation
// --------------------------------------------------

// Accepts a pointer that may be NULL.
// The function does not take ownership of the object.
void PrintValue(const int *ptr) {
    if (ptr == NULL) {
        printf("Error: NULL pointer received.\n");
        return;
    }

    // Safe: ptr is not NULL and the caller must provide
    // a pointer to a live int object.
    int value = *ptr;

    printf("Value received: %d\n", value);
}

// --------------------------------------------------
// 2. Modifying an Object Through a Pointer
// --------------------------------------------------

// The caller provides a pointer to a modifiable int.
void ModifyValue(int *ptr) {
    if (ptr == NULL) {
        printf("Error: Cannot modify through NULL.\n");
        return;
    }

    // Valid when ptr points to a live, modifiable int.
    *ptr = 200;
}

// --------------------------------------------------
// 3. Returning a Pointer to a Local Variable
// --------------------------------------------------

// Returning the address of an automatic local object is invalid.
int *ReturnLocalPointer(void) {
    int local = 300;

    // Expected: Clang may warn with -Wreturn-stack-address.
    // Runtime: Using the returned pointer has undefined behavior.
    // It may produce garbage, appear to work, or crash.
    return &local;
}

// --------------------------------------------------
// 4. Returning a Dynamically Allocated Pointer
// --------------------------------------------------

// The function transfers responsibility for the allocation
// to its caller.
int *CreateDynamicValue(void) {
    int *ptr = malloc(sizeof *ptr);

    if (ptr == NULL) {
        return NULL;
    }

    *ptr = 400;

    return ptr;
}

// --------------------------------------------------
// 5. Incorrect Pointer Retention
// --------------------------------------------------

static const int *savedPointer = NULL;

// Stores a pointer for later use.
// The caller must ensure the pointed-to object outlives its use.
void SavePointer(const int *ptr) {
    savedPointer = ptr;
}

void PrintSavedPointer(void) {
    if (savedPointer == NULL) {
        printf("No pointer has been saved.\n");
        return;
    }

    // Safe only if the original object is still alive.
    int value = *savedPointer;

    printf("Saved value: %d\n", value);
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------

int main(void) {
    // Example 1: Null pointer validation.
    int value = 100;

    PrintValue(&value);
    PrintValue(NULL);

    // Example 2: Modifying through a pointer.
    ModifyValue(&value);

    printf("Modified value: %d\n", value);

    // Example 3: Returning a local pointer.
    int *danglingPtr = ReturnLocalPointer();

    // Expected: Compiler warning at the return statement.
    // Runtime: Dereferencing is undefined behavior.
    // May print garbage, appear to work, or crash.
    //
    // int danglingValue = *danglingPtr;
    // printf("Returned local value: %d\n", danglingValue);

    (void)danglingPtr;

    // Example 4: Returning dynamically allocated memory.
    int *dynamicPtr = CreateDynamicValue();

    if (dynamicPtr == NULL) {
        printf("Dynamic allocation failed.\n");
        return 1;
    }

    printf("Dynamic value: %d\n", *dynamicPtr);

    // Caller owns this allocation and must release it.
    free(dynamicPtr);
    dynamicPtr = NULL;

    // Example 5: Retaining a pointer.
    int savedValue = 500;

    SavePointer(&savedValue);

    // Safe: savedValue is still alive.
    PrintSavedPointer();

    // Do not retain pointers to local objects after their
    // lifetime ends. The same rule applies to savedPointer.

    return 0;
}
