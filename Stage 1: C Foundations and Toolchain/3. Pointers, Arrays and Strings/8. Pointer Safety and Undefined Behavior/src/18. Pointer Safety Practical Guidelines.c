#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --------------------------------------------------
// 1. Initialize Pointers
// --------------------------------------------------

void DemonstrateInitialization(void) {
    // Initialize pointers to NULL when they do not yet reference an object.
    int *ptr = NULL;

    if (ptr == NULL) {
        printf("Pointer is safely initialized to NULL.\n");
    }

    // Assign a valid object address before dereferencing.
    int value = 100;
    ptr = &value;

    int result = *ptr;
    printf("Pointer value: %d\n", result);
}

// --------------------------------------------------
// 2. Validate Function Parameters
// --------------------------------------------------

void PrintValue(const int *ptr) {
    // Never assume a pointer parameter is valid.
    if (ptr == NULL) {
        printf("Cannot print through a NULL pointer.\n");
        return;
    }

    int value = *ptr;
    printf("Function received: %d\n", value);
}

// --------------------------------------------------
// 3. Respect Array Bounds
// --------------------------------------------------

void DemonstrateArrayBounds(void) {
    int numbers[4] = {10, 20, 30, 40};

    size_t length = sizeof numbers / sizeof numbers[0];

    // Iterate only over valid array indices.
    for (size_t i = 0; i < length; i++) {
        int value = numbers[i];
        printf("numbers[%zu] = %d\n", i, value);
    }

    // One-past-the-end pointer may be formed but not dereferenced.
    int *end = numbers + length;

    printf("Array length: %zu\n", length);
    printf("One-past-the-end pointer formed successfully.\n");

    (void)end;
}

// --------------------------------------------------
// 4. Respect Object Lifetimes
// --------------------------------------------------

int *CreateStaticValue(void) {
    // Static storage duration means this object remains alive
    // throughout the execution of the program.
    static int value = 200;

    return &value;
}

void DemonstrateObjectLifetime(void) {
    int *ptr = CreateStaticValue();

    int value = *ptr;
    printf("Static object value: %d\n", value);
}

// --------------------------------------------------
// 5. Manage Dynamic Memory
// --------------------------------------------------

int *CreateDynamicArray(size_t length) {
    if (length == 0) {
        return NULL;
    }

    // calloc initializes all allocated bytes to zero.
    int *ptr = calloc(length, sizeof *ptr);

    if (ptr == NULL) {
        return NULL;
    }

    return ptr;
}

void DemonstrateDynamicMemory(void) {
    size_t length = 5;

    int *numbers = CreateDynamicArray(length);

    if (numbers == NULL) {
        printf("Dynamic allocation failed.\n");
        return;
    }

    // The allocation is valid and initially zero-initialized.
    numbers[0] = 100;
    numbers[1] = 200;

    printf("First element: %d\n", numbers[0]);
    printf("Second element: %d\n", numbers[1]);

    // Release the allocation when it is no longer needed.
    free(numbers);
    numbers = NULL;

    printf("Dynamic memory released.\n");
}

// --------------------------------------------------
// 6. Use Safe String Operations
// --------------------------------------------------

void DemonstrateStringSafety(void) {
    char buffer[16];

    // snprintf respects the destination buffer capacity.
    int written = snprintf(buffer, sizeof buffer, "%s", "Safe C strings");

    if (written < 0) {
        printf("String formatting failed.\n");
        return;
    }

    if ((size_t)written >= sizeof buffer) {
        printf("String was truncated.\n");
        return;
    }

    printf("Stored string: %s\n", buffer);
}

// --------------------------------------------------
// 7. Avoid Returning Local Addresses
// --------------------------------------------------

int *CreateSafePointer(void) {
    // Safe: static object outlives this function call.
    static int value = 300;

    return &value;
}

void DemonstrateSafeReturn(void) {
    int *ptr = CreateSafePointer();

    int value = *ptr;
    printf("Returned pointer value: %d\n", value);
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------

int main(void) {
    printf("1. Pointer initialization\n");
    DemonstrateInitialization();

    printf("\n2. Function parameter validation\n");

    int value = 150;
    PrintValue(&value);
    PrintValue(NULL);

    printf("\n3. Array bounds\n");
    DemonstrateArrayBounds();

    printf("\n4. Object lifetime\n");
    DemonstrateObjectLifetime();

    printf("\n5. Dynamic memory management\n");
    DemonstrateDynamicMemory();

    printf("\n6. String safety\n");
    DemonstrateStringSafety();

    printf("\n7. Safe pointer return\n");
    DemonstrateSafeReturn();

    return 0;
}