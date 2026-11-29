#include <stdio.h>

int main(void) {
	int first = 10;
	int second = 20;

	int *ptr = &first;
	int **doublePtr = &ptr;

	/*
	 * Pointer to pointer to constant data.
	 *
	 * The outer pointer can be reassigned.
	 * The intermediate pointer (*constPtr) can be reassigned.
	 * The underlying integer (**constPtr) cannot be modified
	 * through this pointer chain.
	 */
	const int **constPtr = (const int **)doublePtr;

	printf("Initial value: %d\n", **constPtr);

	// Modifying the underlying integer through constPtr is prohibited.
	// **constPtr = 100; // Compiler error.

	// Reassigning the outer pointer is allowed because it is not const.
	constPtr = (const int **)&ptr;

	// The original integer is not const, so it can be modified directly.
	first = 50;

	printf("After modifying first: %d\n", **constPtr);

	// Reassigning the intermediate pointer is allowed.
	// ptr still belongs to the original pointer chain.
	ptr = &second;

	printf("After changing ptr: %d\n", **constPtr);

	return 0;
}
