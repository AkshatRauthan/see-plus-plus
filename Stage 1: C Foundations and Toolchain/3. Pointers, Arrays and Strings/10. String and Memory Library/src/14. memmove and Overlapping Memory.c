#include <stdio.h>
#include <string.h>
#include <stddef.h>

// Manually implements memmove().
//
// This implementation handles overlapping memory regions
// by choosing the appropriate copying direction.
void *MyMemmove(void *destination, const void *source, size_t count) {
    unsigned char *dest = destination;
    const unsigned char *src = source;

    if (dest == src || count == 0) {
        return destination;
    }

    // When destination begins inside the source region,
    // copy backward to avoid overwriting unread source bytes.
    if (dest > src && dest < src + count) {
        for (size_t i = count; i > 0; i--) {
            dest[i - 1] = src[i - 1];
        }
    } else {
        // Otherwise, copying forward is safe.
        for (size_t i = 0; i < count; i++) {
            dest[i] = src[i];
        }
    }

    return destination;
}

int main(void) {
    // 1. Copy between non-overlapping arrays.
    char source[] = "Hello";
    char destination[20] = {0};

    memmove(destination, source, sizeof source);

    printf("1. Non-overlapping copy: %s\n", destination);

    // 2. Move bytes toward higher addresses.
    char forward[] = "ABCDEFG";

    memmove(forward + 2, forward, 5);

    printf("2. Move right: %s\n", forward);

    // 3. Move bytes toward lower addresses.
    char backward[] = "ABCDEFG";

    memmove(backward, backward + 2, 5);

    printf("3. Move left: %s\n", backward);

    // 4. Move an array within itself.
    int numbers[] = {10, 20, 30, 40, 50, 60};

    memmove(numbers + 2, numbers, 4 * sizeof numbers[0]);

    printf("4. Integer array:");

    for (size_t i = 0; i < 6; i++) {
        printf(" %d", numbers[i]);
    }

    printf("\n");

    // 5. Shift elements toward the beginning.
    int values[] = {10, 20, 30, 40, 50};

    memmove(values, values + 2, 3 * sizeof values[0]);

    printf("5. Shifted array:");

    for (size_t i = 0; i < 5; i++) {
        printf(" %d", values[i]);
    }

    printf("\n");

    // 6. Shift elements toward the end.
    int items[] = {10, 20, 30, 40, 50};

    memmove(items + 1, items, 4 * sizeof items[0]);

    printf("6. Shifted array:");

    for (size_t i = 0; i < 5; i++) {
        printf(" %d", items[i]);
    }

    printf("\n");

    // 7. Remove an element from an array by shifting.
    int list[] = {10, 20, 30, 40, 50};
    size_t length = 5;
    size_t remove_index = 2;

    memmove(
        &list[remove_index],
        &list[remove_index + 1],
        (length - remove_index - 1) * sizeof list[0]
    );

    length--;

    printf("7. After removing element:");

    for (size_t i = 0; i < length; i++) {
        printf(" %d", list[i]);
    }

    printf("\n");

    // 8. Insert an element by shifting existing elements.
    int insert_list[6] = {10, 20, 30, 40, 50};
    size_t insert_length = 5;
    size_t insert_index = 2;
    int new_value = 99;

    memmove(
        &insert_list[insert_index + 1],
        &insert_list[insert_index],
        (insert_length - insert_index) * sizeof insert_list[0]
    );

    insert_list[insert_index] = new_value;
    insert_length++;

    printf("8. After inserting element:");

    for (size_t i = 0; i < insert_length; i++) {
        printf(" %d", insert_list[i]);
    }

    printf("\n");

    // 9. Move a string including its null terminator.
    char message[] = "HelloWorld";

    memmove(message + 5, message, 6);

    printf("9. Overlapping string move: %s\n", message);

    // 10. Zero-byte move.
    char unchanged[] = "Unchanged";

    memmove(unchanged + 2, unchanged, 0);

    printf("10. Zero-byte move: %s\n", unchanged);

    // 11. Use the manual implementation.
    char manual[] = "ABCDEFG";

    MyMemmove(manual + 2, manual, 5);

    printf("11. Manual move right: %s\n", manual);

    // 12. Move in the opposite direction using the manual function.
    char manual_backward[] = "ABCDEFG";

    MyMemmove(manual_backward, manual_backward + 2, 5);

    printf("12. Manual move left: %s\n", manual_backward);

    return 0;
}
