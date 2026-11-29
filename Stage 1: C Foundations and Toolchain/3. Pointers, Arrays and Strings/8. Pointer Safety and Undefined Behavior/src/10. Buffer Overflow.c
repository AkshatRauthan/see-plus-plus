#include <stdio.h>
#include <string.h>

int main(void) {
    // Allocate a buffer capable of holding 5 integers.
    int numbers[5] = {10, 20, 30, 40, 50};

    // --------------------------------------------------
    // 1. Valid Buffer Access
    // --------------------------------------------------

    // Access the last valid element.
    int lastElement = numbers[4];

    printf("Last valid element (numbers[4]): %d\n", lastElement);

    // Calculate the buffer capacity in elements.
    size_t capacity = sizeof(numbers) / sizeof(numbers[0]);

    printf("Buffer capacity: %zu integers\n", capacity);

    // --------------------------------------------------
    // 2. Writing Beyond Buffer Capacity
    // --------------------------------------------------

    // Attempt to write to index 5.
    // Valid indices are 0 through 4.
    //
    // Expected: Compiles without a required diagnostic.
    // Runtime: May appear to work, corrupt nearby memory,
    // or crash with a segmentation fault.
    // ASan should report a stack-buffer-overflow.
    //
    // numbers[5] = 60;

    // --------------------------------------------------
    // 3. Reading Beyond Buffer Capacity
    // --------------------------------------------------

    // Attempt to read index 5.
    //
    // Expected: Compiles; may print garbage, appear to work,
    // or crash. ASan should report a stack-buffer-overflow.
    //
    // int outOfBoundsValue = numbers[5];
    // printf("Out-of-bounds value: %d\n", outOfBoundsValue);

    // --------------------------------------------------
    // 4. String Buffer Overflow
    // --------------------------------------------------

    char buffer[5];

    // This string requires 6 bytes including the null terminator.
    //
    // Expected: The compiler may warn about the overflow.
    // If executed, it writes beyond the buffer's capacity.
    // ASan should report a stack-buffer-overflow.
    //
    // strcpy(buffer, "Hello");

    // Safe: the destination has enough space for "Hi" and '\0'.
    strcpy(buffer, "Hi");

    printf("Safe string: %s\n", buffer);

    // --------------------------------------------------
    // 5. Safe Buffer Writing
    // --------------------------------------------------

    char safeBuffer[10];

    // snprintf limits the number of bytes written,
    // including the terminating null character.
    int written = snprintf(safeBuffer, sizeof(safeBuffer),
                           "%s", "Hello");

    if (written < 0 || (size_t)written >= sizeof(safeBuffer)) {
        printf("String did not fit in the buffer.\n");
        return 1;
    }

    printf("Safely written string: %s\n", safeBuffer);

    return 0;
}
