#include <stddef.h>
#include <stdio.h>

// --------------------------------------------------
// 1. MyMemcpy()
// --------------------------------------------------
// Copies count bytes from source to destination.
//
// PRECONDITIONS:
// - Both memory regions must be valid.
// - Destination must have at least count bytes.
// - Source and destination must not overlap.
//
// Overlapping regions cause undefined behavior.
void *MyMemcpy(void *destination, const void *source, size_t count) {
	unsigned char *dest = destination;
	const unsigned char *src = source;

	for (size_t i = 0; i < count; i++) {
		dest[i] = src[i];
	}

	return destination;
}

// --------------------------------------------------
// 2. MyMemmove()
// --------------------------------------------------
// Copies count bytes while supporting overlapping regions.
//
// The implementation chooses a copy direction based on
// the relative positions of the two regions.
//
// IMPORTANT:
// This educational implementation assumes both pointers
// refer into the same array/object memory region when
// determining overlap. Portable relational comparison
// of unrelated object pointers is not generally valid.
void *MyMemmove(void *destination, const void *source, size_t count) {
	unsigned char *dest = destination;
	const unsigned char *src = source;

	if (destination == source || count == 0) {
		return destination;
	}

	// If destination starts inside the source region,
	// copy backward to avoid overwriting unread bytes.
	if (dest > src && dest < src + count) {
		for (size_t i = count; i > 0; i--) {
			dest[i - 1] = src[i - 1];
		}
	} else {
		// Otherwise, copy forward.
		for (size_t i = 0; i < count; i++) {
			dest[i] = src[i];
		}
	}

	return destination;
}

// --------------------------------------------------
// 3. MyMemset()
// --------------------------------------------------
// Fills count bytes with the converted unsigned-byte value.
void *MyMemset(void *memory, int value, size_t count) {
	unsigned char *bytes = memory;

	// Conversion keeps only the unsigned char value.
	unsigned char byte_value = (unsigned char)value;

	for (size_t i = 0; i < count; i++) {
		bytes[i] = byte_value;
	}

	return memory;
}

// --------------------------------------------------
// 4. MyMemcmp()
// --------------------------------------------------
// Compares two memory regions byte by byte.
//
// Returns:
// - Negative if the first differing byte in a is smaller.
// - Zero if all compared bytes are equal.
// - Positive if the first differing byte in a is greater.
//
// Only the sign of a nonzero result is guaranteed by
// the standard memcmp() contract.
int MyMemcmp(const void *first, const void *second, size_t count) {
	const unsigned char *a = first;
	const unsigned char *b = second;

	for (size_t i = 0; i < count; i++) {
		if (a[i] != b[i]) {
			return (int)a[i] - (int)b[i];
		}
	}

	return 0;
}

// --------------------------------------------------
// 5. MyMemchr()
// --------------------------------------------------
// Searches the first count bytes for a specified byte.
//
// Returns a pointer to the first matching byte,
// or NULL when no matching byte exists.
void *MyMemchr(const void *memory, int value, size_t count) {
	const unsigned char *bytes = memory;
	unsigned char target = (unsigned char)value;

	for (size_t i = 0; i < count; i++) {
		if (bytes[i] == target) {
			return (void *)&bytes[i];
		}
	}

	return NULL;
}

// --------------------------------------------------
// Helper: PrintBytes()
// --------------------------------------------------
// Prints a memory region as hexadecimal bytes.
void PrintBytes(const void *memory, size_t count) {
	const unsigned char *bytes = memory;

	for (size_t i = 0; i < count; i++) {
		printf("%02X ", (unsigned int)bytes[i]);
	}

	printf("\n");
}

int main(void) {
	// 1. Test MyMemcpy().
	char source[] = "Hello";
	char destination[sizeof source];

	MyMemcpy(destination, source, sizeof source);

	printf("1. MyMemcpy: %s\n", destination);

	// 2. Test MyMemmove() with overlapping regions.
	char message[] = "ABCDEFG";

	MyMemmove(message + 2, message, 5);

	printf("2. MyMemmove right shift: %s\n", message);

	// 3. Test MyMemmove() in the opposite direction.
	char reverse[] = "ABCDEFG";

	MyMemmove(reverse, reverse + 2, 5);

	printf("3. MyMemmove left shift: %s\n", reverse);

	// 4. Test MyMemset().
	char buffer[8];

	MyMemset(buffer, 'A', sizeof buffer);

	printf("4. MyMemset: ");
	fwrite(buffer, sizeof buffer, 1, stdout);
	printf("\n");

	// 5. Test MyMemset() with a hexadecimal byte value.
	unsigned char binary[5];

	MyMemset(binary, 0xAB, sizeof binary);

	printf("5. MyMemset bytes: ");
	PrintBytes(binary, sizeof binary);

	// 6. Test MyMemcmp() with identical arrays.
	unsigned char first[] = {10, 20, 30};
	unsigned char second[] = {10, 20, 30};

	printf("6. MyMemcmp identical: %d\n",
		   MyMemcmp(first, second, sizeof first));

	// 7. Test MyMemcmp() with different arrays.
	unsigned char third[] = {10, 20, 30};
	unsigned char fourth[] = {10, 20, 40};

	printf("7. MyMemcmp different: %s\n",
		   MyMemcmp(third, fourth, sizeof third) < 0 ? "First is smaller"
													 : "First is not smaller");

	// 8. Test MyMemchr().
	unsigned char data[] = {0x10, 0x20, 0x30, 0x40};

	unsigned char *found = MyMemchr(data, 0x30, sizeof data);

	if (found != NULL) {
		printf("8. MyMemchr position: %td\n", found - data);
	}

	// 9. Test MyMemchr() with a missing byte.
	found = MyMemchr(data, 0xFF, sizeof data);

	printf("9. MyMemchr missing: %s\n", found == NULL ? "Not found" : "Found");

	// 10. Verify that MyMemcpy() returns destination.
	char copy_source[] = "C language";
	char copy_destination[sizeof copy_source];

	void *returned =
		MyMemcpy(copy_destination, copy_source, sizeof copy_source);

	printf("10. MyMemcpy return: %s\n", returned == copy_destination
											? "Destination address"
											: "Unexpected address");

	// 11. Verify that MyMemset() returns destination.
	returned = MyMemset(buffer, 'Z', sizeof buffer);

	printf("11. MyMemset return: %s\n",
		   returned == buffer ? "Destination address" : "Unexpected address");

	// 12. Test byte conversion in MyMemset().
	unsigned char converted[4];

	MyMemset(converted, 0x123, sizeof converted);

	printf("12. Converted value: ");
	PrintBytes(converted, sizeof converted);

	// 13. Test zero-byte operations with valid buffers.
	MyMemcpy(destination, source, 0);
	MyMemmove(destination, source, 0);
	MyMemset(buffer, 'X', 0);

	printf("13. Zero-byte operations: Completed\n");

	// 14. Search for an embedded null byte.
	unsigned char binary_with_null[] = {0x41, 0x00, 0x42};

	found = MyMemchr(binary_with_null, 0, sizeof binary_with_null);

	if (found != NULL) {
		printf("14. Embedded null position: %td\n", found - binary_with_null);
	}

	/*
	// DANGEROUS EXAMPLE — do not execute:

	char overlapping[] = "ABCDEFG";

	MyMemcpy(overlapping + 2, overlapping, 5);

	// RESULT:
	// Undefined behavior because the source and destination
	// memory regions overlap.
	//
	// It might appear to work on a particular compiler,
	// but memcpy() does not guarantee correct overlapping
	// copies.
	//
	// Use MyMemmove() or the standard memmove() instead.
	*/

	return 0;
}
