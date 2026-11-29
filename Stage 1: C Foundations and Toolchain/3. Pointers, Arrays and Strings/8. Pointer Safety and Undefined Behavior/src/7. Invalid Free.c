#include <stdio.h>
#include <stdlib.h>

int main(void) {
	int stackValue = 100;

	// This variable resides in automatic storage (typically stack).
	int *stackPtr = &stackValue;

	// This pointer refers to dynamically allocated heap memory.
	int *heapPtr = malloc(3 * sizeof *heapPtr);

	if (heapPtr == NULL) {
		printf("Memory allocation failed.\n");
		return 1;
	}

	heapPtr[0] = 10;
	heapPtr[1] = 20;
	heapPtr[2] = 30;

	printf("Stack value: %d\n", stackValue);
	printf("Heap values: %d, %d, %d\n", heapPtr[0], heapPtr[1], heapPtr[2]);

	// --------------------------------------------------
	// INVALID FREE OPERATIONS
	// --------------------------------------------------

	// Attempt to free a stack address.
	// Expected: Runtime abort/crash is common (e.g., invalid pointer).
	// ASan typically reports "attempting free on address which was not
	// malloc-ed".
	// free(stackPtr);

	// Attempt to free an interior pointer rather than the allocation base.
	int *interiorPtr = heapPtr + 1;

	// Expected: Runtime abort/crash is common.
	// ASan typically reports "attempting free on address which was not
	// malloc-ed".
	free(interiorPtr);

	// --------------------------------------------------
	// VALID FREE
	// --------------------------------------------------

	// Only free the original allocation address.
	free(heapPtr);

	// Reset pointer after freeing to avoid accidental reuse.
	heapPtr = NULL;

	printf("Heap allocation released safely.\n");

	return 0;
}
