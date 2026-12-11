#include <stdio.h>
#include <string.h>

// --------------------------------------------------
// 1. Manual implementation of strlen()
// --------------------------------------------------

// Counts characters until the null terminator is reached.
size_t MyStrlen(const char *string) {
	size_t length = 0;

	while (string[length] != '\0') {
		length++;
	}

	return length;
}

// --------------------------------------------------
// 2. Pointer-based implementation
// --------------------------------------------------

size_t MyStrlenPointer(const char *string) {
	const char *start = string;

	// Move the pointer until it reaches '\0'.
	while (*string != '\0') {
		string++;
	}

	// Pointer subtraction gives the number of characters.
	return (size_t)(string - start);
}

int main(void) {
	// --------------------------------------------------
	// 3. Basic strlen() usage
	// --------------------------------------------------

	char language[] = "C Programming";

	printf("String: %s\n", language);
	printf("strlen(): %zu\n", strlen(language));

	// --------------------------------------------------
	// 4. Compare manual implementations
	// --------------------------------------------------

	printf("MyStrlen(): %zu\n", MyStrlen(language));
	printf("MyStrlenPointer(): %zu\n", MyStrlenPointer(language));

	// --------------------------------------------------
	// 5. Empty string
	// --------------------------------------------------

	char empty[] = "";

	// An empty string contains only the null terminator.
	printf("Empty string length: %zu\n", strlen(empty));

	// --------------------------------------------------
	// 6. Single-character string
	// --------------------------------------------------

	char single[] = "A";

	printf("Single character length: %zu\n", strlen(single));

	// --------------------------------------------------
	// 7. Array capacity versus string length
	// --------------------------------------------------

	char message[20] = "Hello";

	printf("Message length: %zu\n", strlen(message));
	printf("Message capacity: %zu\n", sizeof message);

	// --------------------------------------------------
	// 8. Pointer size versus string length
	// --------------------------------------------------

	const char *pointer = "Memory";

	printf("Pointer string length: %zu\n", strlen(pointer));
	printf("Pointer size: %zu\n", sizeof pointer);

	// sizeof pointer measures the pointer itself,
	// not the size of the string it points to.

	// --------------------------------------------------
	// 9. Embedded null character
	// --------------------------------------------------

	char embedded[] = {'C', 'A', '\0', 'T', '\0'};

	// strlen() stops at the first null character.
	printf("Embedded null length: %zu\n", strlen(embedded));

	// --------------------------------------------------
	// 10. Character array without null termination
	// --------------------------------------------------

	char characters[] = {'C', 'A', 'T'};

	// This is a character array, not a valid C string.
	// strlen(characters) would read beyond the array
	// looking for '\0'.
	//
	// Expected outcome:
	// Undefined behavior. It may appear to return a
	// garbage length, read unrelated memory, or crash.
	//
	// Uncomment only when testing with a suitable
	// sanitizer:
	//
	// printf("%zu\n", strlen(characters));

	return 0;
}
