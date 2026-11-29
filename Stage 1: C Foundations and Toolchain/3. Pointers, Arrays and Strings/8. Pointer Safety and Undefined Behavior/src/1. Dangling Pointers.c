#include <stdio.h>

// Returns a pointer to a local variable whose lifetime ends
// when this function returns.
int *CreateDanglingPointer(void) {
	int local = 100;

	// This address belongs to a local object.
	return &local;
}

int main(void) {
	int *ptr = CreateDanglingPointer();

	// ptr now dangles because the local variable "local"
	// ceased to exist when CreateDanglingPointer returned.

	// Uncomment to observe the pointer value (address).
	printf("Dangling pointer address: %p\n", (void *)ptr);
	printf("Dangling pointer value: %d\n", *ptr);

	// Do not dereference ptr here. That would be undefined behavior.
	printf("Pointer is no longer valid to dereference.\n");

	// Even using the dangling pointer value itself can be
	// problematic under C's pointer lifetime rules.
	ptr = NULL;

	// ptr is now a null pointer, not a dangling pointer.
	printf("Pointer reset to NULL.\n");

	return 0;
}
