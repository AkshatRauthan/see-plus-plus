#include <stdio.h>
#include <string.h>
#include <stdint.h>

// Manually implements the basic behavior of memset().
void *MyMemset(void *memory, int value, size_t count) {
    unsigned char *bytes = memory;

    // Convert the supplied value to unsigned char.
    unsigned char byte_value = (unsigned char)value;

    // Fill every requested byte.
    for (size_t i = 0; i < count; i++) {
        bytes[i] = byte_value;
    }

    // Return the original memory address.
    return memory;
}

int main(void) {
    // 1. Initialize a character array with zero bytes.
    char text[10];

    memset(text, 0, sizeof text);

    printf("1. Zeroed character array: \"%s\"\n", text);

    // 2. Fill a character array with a character.
    char letters[10];

    memset(letters, 'A', sizeof letters);

    // Add a null terminator to make it a C string.
    letters[sizeof letters - 1] = '\0';

    printf("2. Filled character array: %s\n", letters);

    // 3. Fill a byte array with a hexadecimal value.
    unsigned char bytes[5];

    memset(bytes, 0xAB, sizeof bytes);

    printf("3. Filled bytes:");

    for (size_t i = 0; i < sizeof bytes; i++) {
        printf(" 0x%02X", (unsigned int)bytes[i]);
    }

    printf("\n");

    // 4. Zero-initialize an integer array.
    int numbers[5];

    memset(numbers, 0, sizeof numbers);

    printf("4. Zeroed integer array:");

    for (size_t i = 0; i < 5; i++) {
        printf(" %d", numbers[i]);
    }

    printf("\n");

    // 5. Demonstrate why memset(array, 1, ...) does not
    // initialize integer elements to the value 1.
    //
    // This example inspects the resulting object representation
    // as bytes rather than assuming a particular integer value.
    int values[3];

    memset(values, 1, sizeof values);

    unsigned char *value_bytes = (unsigned char *)values;

    printf("5. Bytes after memset with 1:");

    for (size_t i = 0; i < sizeof values; i++) {
        printf(" %02X", (unsigned int)value_bytes[i]);
    }

    printf("\n");

    // 6. Fill a memory region with 0xFF.
    unsigned char buffer[4];

    memset(buffer, 0xFF, sizeof buffer);

    printf("6. FF-filled buffer:");

    for (size_t i = 0; i < sizeof buffer; i++) {
        printf(" %02X", (unsigned int)buffer[i]);
    }

    printf("\n");

    // 7. Clear part of an existing buffer.
    char message[] = "Hello World";

    memset(message, 0, 5);

    printf("7. Partially cleared string: \"%s\"\n", message);

    // 8. Fill only a selected section of an array.
    char section[10] = "ABCDEFGHI";

    memset(section + 3, 'X', 4);

    printf("8. Partially filled string: %s\n", section);

    // 9. Initialize a structure with zero bytes.
    struct Data {
        int id;
        int count;
    };

    struct Data data;

    memset(&data, 0, sizeof data);

    printf("9. Zeroed structure: id=%d, count=%d\n",
           data.id, data.count);

    // 10. Zero bytes requested.
    char unchanged[] = "Hello";

    memset(unchanged, 'X', 0);

    printf("10. Zero-byte operation: %s\n", unchanged);

    // 11. Value is converted to unsigned char.
    unsigned char converted[4];

    memset(converted, 0x123, sizeof converted);

    printf("11. Converted byte value:");

    for (size_t i = 0; i < sizeof converted; i++) {
        printf(" 0x%02X", (unsigned int)converted[i]);
    }

    printf("\n");

    // 12. Use the manual implementation.
    char manual[10];

    MyMemset(manual, 'Z', 5);
    manual[5] = '\0';

    printf("12. Manual memset: %s\n", manual);

    // 13. Use memset to prepare a byte buffer.
    unsigned char packet[8];

    memset(packet, 0, sizeof packet);

    packet[0] = 0x45;
    packet[1] = 0x00;
    packet[2] = 0x12;
    packet[3] = 0x34;

    printf("13. Packet bytes:");

    for (size_t i = 0; i < sizeof packet; i++) {
        printf(" %02X", (unsigned int)packet[i]);
    }

    printf("\n");

    /*
    // DANGEROUS EXAMPLE — do not execute:

    int numbers[4];

    memset(numbers, 1, sizeof numbers);

    printf("%d\n", numbers[0]);

    // Each byte receives 0x01.
    // This does NOT mean each integer receives the value 1.
    //
    // On a typical 32-bit int representation, the bytes become:
    // 01 01 01 01
    //
    // This is commonly the integer value 16843009, not 1.
    //
    // More generally, arbitrary byte patterns can produce
    // unexpected values or representations.
    //
    // Use a loop or explicit initialization when assigning
    // a nonzero integer value to every element.
    */

    return 0;
}
