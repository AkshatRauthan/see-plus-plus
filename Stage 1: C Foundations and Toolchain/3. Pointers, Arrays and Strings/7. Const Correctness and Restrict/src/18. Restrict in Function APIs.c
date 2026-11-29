#include <stddef.h>
#include <stdio.h>

// Copies elements from the source buffer to the destination buffer.
//
// restrict communicates an access contract that allows the compiler
// to optimize accesses under the assumption that the contract is followed.
void CopyArray(int *restrict destination, const int *restrict source, size_t length) {
	for (size_t i = 0; i < length; i++) {
		destination[i] = source[i];
	}
}

// Scales an array and writes the results into a separate output buffer.
void ScaleArray(const int *restrict input, int *restrict output, size_t length, int factor) {
	for (size_t i = 0; i < length; i++) {
		output[i] = input[i] * factor;
	}
}

int main(void) {
	int source[] = {10, 20, 30, 40, 50};
	int copied[5] = {0};
	int scaled[5] = {0};

	// Source and destination are separate arrays.
	CopyArray(copied, source, 5);

	// Input and output are separate arrays.
	ScaleArray(source, scaled, 5, 3);

	printf("Source:  ");
	for (size_t i = 0; i < 5; i++) {
		printf("%d ", source[i]);
	}

	printf("\nCopied:  ");
	for (size_t i = 0; i < 5; i++) {
		printf("%d ", copied[i]);
	}

	printf("\nScaled:  ");
	for (size_t i = 0; i < 5; i++) {
		printf("%d ", scaled[i]);
	}

	printf("\n");

	return 0;
}
