#include <stdio.h>
#include <string.h>

int main(void) {
	// --------------------------------------------------
	// 1. String length
	// --------------------------------------------------

	char language[] = "C Programming";

	// strlen() returns the number of characters before '\0'.
	size_t length = strlen(language);

	printf("String: %s\n", language);
	printf("Length: %zu\n", length);

	// --------------------------------------------------
	// 2. String copying
	// --------------------------------------------------

	char copied[30];

	// strcpy() copies the source string including '\0'.
	strcpy(copied, language);

	printf("Copied: %s\n", copied);

	// --------------------------------------------------
	// 3. String concatenation
	// --------------------------------------------------

	char message[50] = "Learning ";

	// strcat() appends the source to the destination.
	strcat(message, language);

	printf("Concatenated: %s\n", message);

	// --------------------------------------------------
	// 4. String comparison
	// --------------------------------------------------

	char first[] = "Apple";
	char second[] = "Apple";

	// strcmp() returns zero when the strings are equal.
	int comparison = strcmp(first, second);

	printf("Comparison result: %d\n", comparison);

	// --------------------------------------------------
	// 5. Character searching
	// --------------------------------------------------

	char *character = strchr(language, 'P');

	if (character != NULL) {
		printf("Character found: %s\n", character);
	}

	// --------------------------------------------------
	// 6. Substring searching
	// --------------------------------------------------

	char *substring = strstr(language, "gram");

	if (substring != NULL) {
		printf("Substring found: %s\n", substring);
	}

	// --------------------------------------------------
	// 7. Memory initialization
	// --------------------------------------------------

	int numbers[5];

	// memset() fills memory byte by byte.
	// This sets every byte to zero.
	memset(numbers, 0, sizeof numbers);

	printf("First number after memset: %d\n", numbers[0]);

	// --------------------------------------------------
	// 8. Memory copying
	// --------------------------------------------------

	int source[] = {10, 20, 30, 40, 50};
	int destination[5];

	// memcpy() copies the object representation byte by byte.
	memcpy(destination, source, sizeof source);

	printf("Copied numbers: ");

	for (size_t i = 0; i < 5; i++) {
		printf("%d ", destination[i]);
	}

	printf("\n");

	// --------------------------------------------------
	// 9. Memory comparison
	// --------------------------------------------------

	int another[] = {10, 20, 30, 40, 50};

	// memcmp() compares the first n bytes.
	int memoryComparison = memcmp(source, another, sizeof source);

	printf("Memory comparison: %d\n", memoryComparison);

	return 0;
}
