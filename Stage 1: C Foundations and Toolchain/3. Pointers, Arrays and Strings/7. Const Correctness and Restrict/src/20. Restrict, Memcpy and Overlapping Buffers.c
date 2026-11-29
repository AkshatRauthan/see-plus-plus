#include <stdio.h>
#include <string.h>

// Demonstrates copying between non-overlapping buffers using memcpy.
void CopyNonOverlapping(void) {
	char source[] = "Hello, C!";
	char destination[sizeof source];

	// The source and destination are separate objects.
	memcpy(destination, source, sizeof source);

	printf("memcpy result: %s\n", destination);
}

// Demonstrates overlapping buffer copying using memmove.
void CopyOverlapping(void) {
	char text[] = "ABCDEFGHIJ";

	// Move the characters right by two positions.
	// The source and destination regions overlap.
	// memmove handles this overlap safely.
	memmove(text + 2, text, 8);

	printf("memmove result: %s\n", text);
}

// A restricted copy API for non-overlapping buffers.
void CopyRestricted(char *restrict destination, const char *restrict source, size_t length) {
	for (size_t i = 0; i < length; i++) {
		destination[i] = source[i];
	}
}

int main(void) {
	char source[] = "Restricted copy";
	char destination[sizeof source];

	CopyNonOverlapping();
	CopyOverlapping();

	// Separate arrays satisfy the intended restricted-copy contract.
	CopyRestricted(destination, source, sizeof source);

	printf("restrict result: %s\n", destination);

	return 0;
}
