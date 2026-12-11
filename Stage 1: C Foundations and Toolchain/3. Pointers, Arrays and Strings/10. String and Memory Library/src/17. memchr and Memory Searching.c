#include <stdio.h>
#include <string.h>
#include <stddef.h>

// Manually implements the basic behavior of memchr().
void *MyMemchr(const void *memory, int character, size_t count) {
    const unsigned char *bytes = memory;

    // Convert the search value to an unsigned byte.
    unsigned char target = (unsigned char)character;

    for (size_t i = 0; i < count; i++) {
        if (bytes[i] == target) {
            // Return the address of the first matching byte.
            return (void *)&bytes[i];
        }
    }

    // No matching byte was found.
    return NULL;
}

int main(void) {
    // 1. Search for a character in a string.
    char message[] = "Hello, World!";

    char *result = memchr(message, 'W', sizeof message);

    if (result != NULL) {
        printf("1. Found character: %c\n", *result);
        printf("   Position: %td\n", result - message);
    }

    // 2. Search for a character that does not exist.
    result = memchr(message, 'Z', sizeof message);

    printf("2. Missing character: %s\n",
           result == NULL ? "Not found" : "Found");

    // 3. Find the first occurrence of a repeated byte.
    char repeated[] = "banana";

    result = memchr(repeated, 'a', sizeof repeated);

    if (result != NULL) {
        printf("3. First 'a' position: %td\n",
               result - repeated);
    }

    // 4. Search for the terminating null byte.
    result = memchr(message, '\0', sizeof message);

    if (result != NULL) {
        printf("4. Null terminator position: %td\n",
               result - message);
    }

    // 5. Search a binary buffer.
    unsigned char binary[] = {
        0x10, 0x20, 0x30, 0x40, 0x20, 0x50
    };

    unsigned char *byte_result =
        memchr(binary, 0x20, sizeof binary);

    if (byte_result != NULL) {
        printf("5. Binary byte found at index: %td\n",
               byte_result - binary);
    }

    // 6. Search for a null byte inside binary data.
    unsigned char binary_with_null[] = {
        0x41, 0x42, 0x00, 0x43, 0x44
    };

    byte_result = memchr(
        binary_with_null,
        0x00,
        sizeof binary_with_null
    );

    if (byte_result != NULL) {
        printf("6. Embedded null found at index: %td\n",
               byte_result - binary_with_null);
    }

    // 7. Search only part of a memory region.
    unsigned char partial[] = {
        10, 20, 30, 40, 50
    };

    byte_result = memchr(partial, 40, 3);

    printf("7. Search first three bytes: %s\n",
           byte_result == NULL ? "Not found" : "Found");

    // 8. Search the complete region.
    byte_result = memchr(partial, 40, sizeof partial);

    if (byte_result != NULL) {
        printf("8. Full search position: %td\n",
               byte_result - partial);
    }

    // 9. Search for a byte value greater than 127.
    unsigned char high_bytes[] = {
        0x10, 0x80, 0xFE, 0xFF
    };

    byte_result = memchr(high_bytes, 0xFE, sizeof high_bytes);

    if (byte_result != NULL) {
        printf("9. High byte found: 0x%02X\n",
               (unsigned int)*byte_result);
    }

    // 10. Search using a zero-byte count.
    byte_result = memchr(binary, 0x10, 0);

    printf("10. Zero-byte search: %s\n",
           byte_result == NULL ? "Not found" : "Found");

    // 11. Use the manual implementation.
    unsigned char manual_data[] = {
        0xAA, 0xBB, 0xCC, 0xDD
    };

    byte_result = MyMemchr(
        manual_data,
        0xCC,
        sizeof manual_data
    );

    if (byte_result != NULL) {
        printf("11. Manual search position: %td\n",
               byte_result - manual_data);
    }

    // 12. Search a packet for a specific marker byte.
    unsigned char packet[] = {
        0x45, 0x00, 0x12, 0x34,
        0xFF, 0x00, 0xAB, 0xCD
    };

    byte_result = memchr(packet, 0xFF, sizeof packet);

    if (byte_result != NULL) {
        printf("12. Packet marker position: %td\n",
               byte_result - packet);
    }

    /*
    // DANGEROUS EXAMPLE — do not execute:

    unsigned char buffer[4] = {10, 20, 30, 40};

    unsigned char *found = memchr(buffer, 30, 10);

    // RESULT:
    // Undefined behavior.
    //
    // memchr() is instructed to inspect 10 bytes, but the
    // buffer contains only 4 bytes.
    //
    // It may read beyond the array, trigger AddressSanitizer,
    // or crash.
    //
    // Never specify a count greater than the accessible
    // memory region.
    */

    return 0;
}
