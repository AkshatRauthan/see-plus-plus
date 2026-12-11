#include <stdio.h>
#include <string.h>
#include <stdint.h>

// Manually implements the basic behavior of memcpy().
//
// This implementation assumes that:
// - Both memory regions are valid.
// - The destination has enough capacity.
// - The regions do not overlap.
void *MyMemcpy(void *destination, const void *source, size_t count) {
    unsigned char *dest = destination;
    const unsigned char *src = source;

    // Copy one byte at a time.
    for (size_t i = 0; i < count; i++) {
        dest[i] = src[i];
    }

    // memcpy() returns the original destination pointer.
    return destination;
}

int main(void) {
    // 1. Copy a string.
    char source[] = "Hello World";
    char destination[20];

    memcpy(destination, source, strlen(source) + 1);

    printf("1. Copied string: %s\n", destination);

    // 2. Copy an integer array.
    int numbers[] = {10, 20, 30, 40, 50};
    int copied_numbers[5];

    memcpy(copied_numbers, numbers, sizeof numbers);

    printf("2. Copied integer array:");

    for (size_t i = 0; i < 5; i++) {
        printf(" %d", copied_numbers[i]);
    }

    printf("\n");

    // 3. Copy only part of an array.
    int partial_source[] = {100, 200, 300, 400, 500};
    int partial_destination[5] = {0};

    memcpy(partial_destination,
           partial_source,
           3 * sizeof partial_source[0]);

    printf("3. Partial copy:");

    for (size_t i = 0; i < 5; i++) {
        printf(" %d", partial_destination[i]);
    }

    printf("\n");

    // 4. Copy raw bytes from one character array to another.
    unsigned char bytes[] = {0x10, 0x20, 0x30, 0x40};
    unsigned char copied_bytes[sizeof bytes];

    memcpy(copied_bytes, bytes, sizeof bytes);

    printf("4. Copied bytes:");

    for (size_t i = 0; i < sizeof copied_bytes; i++) {
        printf(" 0x%02X", (unsigned int)copied_bytes[i]);
    }

    printf("\n");

    // 5. Copy a single integer using sizeof.
    int original = 12345;
    int duplicate = 0;

    memcpy(&duplicate, &original, sizeof original);

    printf("5. Copied integer: %d\n", duplicate);

    // 6. Copy a structure.
    struct Point {
        int x;
        int y;
    };

    struct Point point = {10, 20};
    struct Point copied_point;

    memcpy(&copied_point, &point, sizeof point);

    printf("6. Copied structure: (%d, %d)\n",
           copied_point.x,
           copied_point.y);

    // 7. Copy a portion of a string.
    char word[] = "Programming";
    char portion[5] = {0};

    memcpy(portion, word, 4);

    printf("7. Partial string: %s\n", portion);

    // 8. Copy using the returned destination pointer.
    char returned_destination[20] = {0};

    char *returned_pointer = memcpy(
        returned_destination,
        "Clang",
        sizeof "Clang"
    );

    printf("8. Returned pointer result: %s\n",
           returned_pointer);

    // 9. Copy zero bytes.
    char zero_source[] = "Source";
    char zero_destination[] = "Target";

    memcpy(zero_destination, zero_source, 0);

    printf("9. Zero-byte copy: %s\n", zero_destination);

    // 10. Use the manual implementation.
    char manual_source[] = "Manual Copy";
    char manual_destination[20] = {0};

    MyMemcpy(
        manual_destination,
        manual_source,
        sizeof manual_source
    );

    printf("10. Manual copy: %s\n", manual_destination);

    // 11. Demonstrate copying bytes into an integer.
    uint32_t original_value = UINT32_C(0x12345678);
    unsigned char representation[sizeof original_value];

    memcpy(representation, &original_value, sizeof original_value);

    printf("11. Integer bytes in memory:");

    for (size_t i = 0; i < sizeof representation; i++) {
        printf(" %02X", (unsigned int)representation[i]);
    }

    printf("\n");

    /*
    // DANGEROUS EXAMPLE — do not execute:

    char text[] = "Hello World";

    memcpy(text + 2, text, 5);

    // Source and destination overlap:
    //
    // Source:      text[0] through text[4]
    // Destination: text[2] through text[6]
    //
    // memcpy() requires the memory regions not to overlap.
    //
    // RESULT:
    // Undefined behavior. The result may look corrupted,
    // appear to work, or be detected by a sanitizer.
    //
    // Use memmove() when the memory regions may overlap.
    */

    /*
    // DANGEROUS EXAMPLE — do not execute:

    int source_array[] = {10, 20, 30};
    int destination_array[2];

    memcpy(destination_array,
           source_array,
           sizeof source_array);

    // The destination only has space for two integers,
    // but the operation copies three.
    //
    // RESULT:
    // Undefined behavior. Writes beyond the destination array
    // may corrupt adjacent memory, trigger AddressSanitizer,
    // or cause a crash.
    */

    return 0;
}
