#include <stdio.h>

int main(void) {
	int numbers[] = {10, 20, 30, 40, 50};
	int *ptr = numbers;

	// Valid accesses: indices 0 through 4.
	int firstElement = *ptr;
	int thirdElement = *(ptr + 2);
	int lastElement = *(ptr + 4);

	printf("First element (numbers[0]): %d\n", firstElement);
	printf("Third element (numbers[2]): %d\n", thirdElement);
	printf("Last element (numbers[4]): %d\n", lastElement);

	// One-past-the-end pointer formation is valid.
	int *end = numbers + 5;

	// Valid: comparing the one-past-the-end pointer.
	int reachedBoundary = (end == numbers + 5);

	printf("Reached array boundary: %s\n", reachedBoundary ? "Yes" : "No");

	// --------------------------------------------------
	// INVALID OPERATIONS
	// --------------------------------------------------

	// Dereferencing one-past-the-end pointer.
	// Expected: Compiles; may print garbage, appear to work,
	// or crash with a segmentation fault. No guaranteed outcome.
	int outOfBoundsValue = *end;
	printf("One-past-the-end value: %d\n", outOfBoundsValue);

	// Accessing index 5, outside the array.
	// Expected: Compiles; may print garbage, appear to work,
	// or crash with a segmentation fault. No guaranteed outcome.
	int sixthElement = *(ptr + 5);
	printf("Sixth element (numbers[5]): %d\n", sixthElement);

	// Pointer arithmetic beyond the one-past-the-end boundary.
	// Expected: Compiles; generally no diagnostic required.
	// Undefined behavior occurs when forming this pointer.
	int *invalid = numbers + 6;
	printf("Two-past-the-end value: %d\n", *invalid);

	return 0;
}
