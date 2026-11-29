/**
	const int *ptr = &first;

	This declares a pointer to constant unmodifiable integer data.
	- The pointed-to integer canont be modified.
	- The pointer can be reassigned after initialization.
*/

#include <stdio.h>

int main(void) {
	int first = 10;
	int second = 20;

	// Pointer to constant data.
	// We cannot modify the pointed-to value through this pointer.
	const int *ptr = &first;

	printf("Initial value: %d\n", *ptr);

	// Reassigning the pointer is allowed.
	ptr = &second;

	printf("After reassignment: %d\n", *ptr);

	// Modifying the pointed-to value through ptr is not allowed.
	// *ptr = 30; // Compiler error: read-only access through ptr.

	// The original variable is not necessarily constant.
	// It can still be modified through another non-const pointer.
	second = 50;

	printf("After modifying second directly: %d\n", *ptr);

	return 0;
}
