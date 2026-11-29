#include <stdio.h>

// Demonstrates safe handling of a null pointer.
void PrintValue(const int *ptr) {
    // Always validate a pointer before dereferencing it
    // when NULL is a possible input.
    if (ptr == NULL) {
        printf("Error: NULL pointer received.\n");
        return;
    }

    // Safe because ptr is confirmed to be non-NULL.
    printf("Value: %d\n", *ptr);
}

int main(void) {
    int value = 100;

    // A pointer initialized to NULL points to no valid object.
    int *ptr = NULL;

    // Check the pointer before accessing the object it points to.
    if (ptr == NULL) {
        printf("ptr is NULL.\n");
    }

    // Dereferencing a NULL pointer is undefined behavior.
    // Uncommenting this may crash or cause other unexpected behavior.
	printf("Address Of Null Pointer: %p\n", (void *)ptr);
    // printf("Value Of Null Pointer: %d\n", *ptr); // Segmentation Fault: No address to dereference

    // Assign ptr the address of a valid object.
    ptr = &value;

    // Now ptr can safely be dereferenced.
    printf("ptr is no longer NULL.\n");
    printf("Value pointed to by ptr: %d\n", *ptr);

    // Demonstrate null-pointer validation inside a function.
    PrintValue(ptr);
    PrintValue(NULL);

    return 0;
}
