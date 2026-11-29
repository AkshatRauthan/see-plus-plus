#include <stdio.h>
#include <stdlib.h>

// --------------------------------------------------
// Example 1: Returning a pointer to a local variable
// --------------------------------------------------

int *CreateDanglingPointer(void) {
    int local = 100;

    // Invalid: local has automatic storage duration.
    // Its lifetime ends when this function returns.
    // Expected: Clang may warn with -Wreturn-stack-address.
    return &local;
}

// --------------------------------------------------
// Example 2: Returning a pointer to a static variable
// --------------------------------------------------

int *CreateStaticPointer(void) {
    // Static local variables retain their lifetime
    // throughout the entire execution of the program.
    static int value = 200;

    // Valid: value continues to exist after this function returns.
    return &value;
}

// --------------------------------------------------
// Example 3: Returning a pointer to dynamically allocated memory
// --------------------------------------------------

int *CreateDynamicPointer(void) {
    // Allocate memory on the heap.
    int *ptr = malloc(sizeof *ptr);

    // Handle allocation failure.
    if (ptr == NULL) {
        return NULL;
    }

    // Initialize the allocated memory.
    *ptr = 300;

    // Valid: allocated memory remains alive until free() is called.
    return ptr;
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------

int main(void) {
    // Example 1: Dangling pointer.
    int *danglingPtr = CreateDanglingPointer();

    // The returned pointer refers to an object whose lifetime ended.
    // Expected: Compiler warning is likely.
    // Dereferencing may produce garbage, appear to work, or crash.
    // Undefined behavior is not guaranteed to cause a segfault.
    //
    // int danglingValue = *danglingPtr;
    // printf("Dangling pointer value: %d\n", danglingValue);

    printf("Dangling pointer example completed.\n");

    // Example 2: Static storage duration.
    int *staticPtr = CreateStaticPointer();

    // Safe: the static object is still alive.
    int staticValue = *staticPtr;

    printf("Static pointer value: %d\n", staticValue);

    // Example 3: Dynamic allocation.
    int *dynamicPtr = CreateDynamicPointer();

    // Check whether allocation succeeded.
    if (dynamicPtr == NULL) {
        printf("Dynamic memory allocation failed.\n");
        return 1;
    }

    // Safe: the allocated object is still alive.
    int dynamicValue = *dynamicPtr;

    printf("Dynamic pointer value: %d\n", dynamicValue);

    // The caller is responsible for releasing allocated memory.
    free(dynamicPtr);
    dynamicPtr = NULL;

    printf("Dynamic memory released successfully.\n");

    return 0;
}
