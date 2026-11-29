#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // Allocate memory for one integer on the heap.
    int *ptr = malloc(sizeof *ptr);

    // Check whether allocation succeeded.
    if (ptr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // Store a value in the allocated memory.
    *ptr = 100;

    int beforeFree = *ptr;
    printf("Value before free: %d\n", beforeFree);

    // Release the allocated memory.
    free(ptr);

    // ptr still contains the old address, but the allocation
    // is no longer valid to access.

    // --------------------------------------------------
    // USE AFTER FREE
    // --------------------------------------------------

    // Attempt to read memory after it has been freed.
    // Expected: May print the old value (100), garbage, or crash.
    // AddressSanitizer should detect this as heap-use-after-free.
    int afterFree = *ptr;
    printf("Value after free: %d\n", afterFree);

    // Attempt to write to freed memory.
    // Expected: May appear to work, corrupt allocator metadata,
    // or crash. AddressSanitizer should detect this.
    *ptr = 500;
	printf("Value past updation after free: %d\n", afterFree);

    // Reset the pointer to NULL after freeing.
    // This prevents accidentally reusing this dangling pointer.
    ptr = NULL;

    printf("Pointer reset to NULL after free.\n");

    return 0;
}
