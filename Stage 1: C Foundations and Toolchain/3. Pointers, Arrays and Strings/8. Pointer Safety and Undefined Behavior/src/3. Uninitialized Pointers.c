#include <stdio.h>

int main(void) {
	// Declared without initialization.
	// ptr contains an indeterminate value.
	int *ptr;

	// Do not dereference or use this pointer.
	// Its value is indeterminate, so using it can cause undefined behavior.
	printf("Value Of Uninitialized Pointer: %d\n", *ptr);

	// Initialize ptr to NULL so it has a known, safe state.
	ptr = NULL;

	printf("Pointer initialized to NULL.\n");

	// Check before attempting to dereference.
	if (ptr == NULL) {
		printf("ptr does not point to a valid object.\n");
	}

	// Assign it the address of a valid object.
	int value = 42;
	ptr = &value;

	// ptr is now initialized with a valid address.
	printf("Value pointed to by ptr: %d\n", *ptr);

	return 0;
}
