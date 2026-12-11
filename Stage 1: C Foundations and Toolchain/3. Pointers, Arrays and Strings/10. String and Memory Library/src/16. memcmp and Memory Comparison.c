#include <stdio.h>
#include <string.h>
#include <stddef.h>

// Manually implements the basic behavior of memcmp().
int MyMemcmp(const void *first, const void *second, size_t count) {
    const unsigned char *a = first;
    const unsigned char *b = second;

    for (size_t i = 0; i < count; i++) {
        if (a[i] != b[i]) {
            // Return the difference between the first
            // pair of unequal unsigned bytes.
            return (int)a[i] - (int)b[i];
        }
    }

    return 0;
}

int main(void) {
    // 1. Compare identical byte arrays.
    unsigned char first[] = {10, 20, 30, 40};
    unsigned char second[] = {10, 20, 30, 40};

    printf("1. Identical arrays: %d\n",
           memcmp(first, second, sizeof first));

    // 2. Compare arrays with different contents.
    unsigned char third[] = {10, 20, 30, 40};
    unsigned char fourth[] = {10, 20, 50, 40};

    printf("2. Different arrays: %d\n",
           memcmp(third, fourth, sizeof third));

    // 3. Compare only part of the arrays.
    unsigned char partial_a[] = {10, 20, 30, 40};
    unsigned char partial_b[] = {10, 20, 50, 40};

    printf("3. Partial comparison: %d\n",
           memcmp(partial_a, partial_b, 2));

    // 4. Compare zero bytes.
    printf("4. Zero-byte comparison: %d\n",
           memcmp(partial_a, partial_b, 0));

    // 5. Compare character arrays.
    char text_a[] = "Hello";
    char text_b[] = "Hello";

    printf("5. Identical strings: %d\n",
           memcmp(text_a, text_b, sizeof text_a));

    // 6. Compare strings with different characters.
    char text_c[] = "Apple";
    char text_d[] = "Banana";

    printf("6. Different strings: %d\n",
           memcmp(text_c, text_d, 5));

    // 7. Compare memory containing null bytes.
    unsigned char binary_a[] = {0x41, 0x00, 0x42};
    unsigned char binary_b[] = {0x41, 0x00, 0x43};

    printf("7. Binary comparison: %d\n",
           memcmp(binary_a, binary_b, sizeof binary_a));

    // 8. Demonstrate that memcmp() does not stop at '\0'.
    char string_a[] = {'A', '\0', 'X'};
    char string_b[] = {'A', '\0', 'Y'};

    printf("8. Compare after null byte: %d\n",
           memcmp(string_a, string_b, sizeof string_a));

    // 9. Compare integer arrays as raw memory.
    int numbers_a[] = {10, 20, 30};
    int numbers_b[] = {10, 20, 30};

    printf("9. Integer memory comparison: %d\n",
           memcmp(numbers_a, numbers_b, sizeof numbers_a));

    // 10. Compare only the first integer's bytes.
    int values_a[] = {100, 200};
    int values_b[] = {100, 300};

    printf("10. First integer comparison: %d\n",
           memcmp(values_a, values_b, sizeof values_a[0]));

    // 11. Compare case-sensitive character data.
    char lowercase[] = "hello";
    char uppercase[] = "Hello";

    printf("11. Case comparison: %d\n",
           memcmp(lowercase, uppercase, 5));

    // 12. Use the manual implementation.
    unsigned char manual_a[] = {0x10, 0x20, 0x30};
    unsigned char manual_b[] = {0x10, 0x20, 0x40};

    printf("12. Manual comparison: %d\n",
           MyMemcmp(manual_a, manual_b, sizeof manual_a));

    // 13. Compare byte buffers with a shared prefix.
    unsigned char packet_a[] = {0x45, 0x00, 0x12, 0x34};
    unsigned char packet_b[] = {0x45, 0x00, 0x12, 0x35};

    printf("13. Packet comparison: %d\n",
           memcmp(packet_a, packet_b, sizeof packet_a));

    /*
    // DANGEROUS EXAMPLE — do not execute:

    unsigned char first_buffer[4] = {1, 2, 3, 4};
    unsigned char second_buffer[2] = {1, 2};

    int result = memcmp(first_buffer, second_buffer, 4);

    // The second buffer only contains two accessible bytes.
    // memcmp() is instructed to read four bytes from it.
    //
    // RESULT:
    // Undefined behavior. It may read beyond the array,
    // trigger AddressSanitizer, or crash.
    //
    // Ensure both memory regions contain at least count
    // accessible bytes before calling memcmp().
    */

    return 0;
}
