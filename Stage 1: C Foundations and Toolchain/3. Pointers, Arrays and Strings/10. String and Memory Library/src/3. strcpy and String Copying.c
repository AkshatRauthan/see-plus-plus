#include <stdio.h>
#include <string.h>

// --------------------------------------------------
// 1. Manual implementation of strcpy()
// --------------------------------------------------

char *MyStrcpy(char *destination, const char *source) {
    char *start = destination;

    // Copy every character, including the null terminator.
    while ((*destination++ = *source++) != '\0') {
        // Copy happens in the loop condition.
    }

    // Return the original destination pointer.
    return start;
}

// --------------------------------------------------
// 2. Manual copying using array indexing
// --------------------------------------------------

void MyStrcpyIndex(char destination[], const char source[]) {
    size_t i = 0;

    while (source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }

    // Always copy the null terminator too.
    destination[i] = '\0';
}

int main(void) {
    // --------------------------------------------------
    // 3. Basic strcpy()
    // --------------------------------------------------

    char source[] = "Hello";
    char destination[20];

    strcpy(destination, source);

    printf("Source: %s\n", source);
    printf("Destination: %s\n", destination);

    // --------------------------------------------------
    // 4. Manual copying
    // --------------------------------------------------

    char manual[20];

    MyStrcpy(manual, source);

    printf("Manual copy: %s\n", manual);

    // --------------------------------------------------
    // 5. Copy using array indexing
    // --------------------------------------------------

    char indexed[20];

    MyStrcpyIndex(indexed, source);

    printf("Indexed copy: %s\n", indexed);

    // --------------------------------------------------
    // 6. Copying into an exact-sized destination
    // --------------------------------------------------

    // "Cat" needs four bytes:
    // C, a, t, '\0'.
    char exact[4];

    strcpy(exact, "Cat");

    printf("Exact-sized copy: %s\n", exact);

    // --------------------------------------------------
    // 7. Copying an empty string
    // --------------------------------------------------

    char empty[10] = "Existing";
    char emptySource[] = "";

    // The destination becomes an empty string.
    // Only its first byte is overwritten with '\0'.
    strcpy(empty, emptySource);

    printf("Empty copy: \"%s\"\n", empty);

    // --------------------------------------------------
    // 8. Copying a shorter string over a longer one
    // --------------------------------------------------

    char reused[20] = "Programming";
    char shorter[] = "C";

    strcpy(reused, shorter);

    // Bytes after the new null terminator are unchanged.
    // String functions no longer consider them part
    // of the string.
    printf("Reused destination: %s\n", reused);

    // --------------------------------------------------
    // 9. Returning the destination pointer
    // --------------------------------------------------

    char returned[20];

    char *result = strcpy(returned, "Pointer");

    printf("Returned pointer content: %s\n", result);
    printf("Returned pointer is destination: %s\n",
           result == returned ? "Yes" : "No");

    // --------------------------------------------------
    // 10. Insufficient destination capacity
    // --------------------------------------------------

    char small[4];

    // "Hello" requires six bytes, including '\0'.
    //
    // strcpy() does not check destination capacity.
    //
    // Expected outcome:
    // Undefined behavior due to writing beyond small.
    // It may corrupt nearby memory, appear to work,
    // or crash. ASan will commonly report a
    // stack-buffer-overflow.
    //
    // Uncomment only when testing with sanitizers:
    //
    // strcpy(small, "Hello");

    // --------------------------------------------------
    // 11. Source and destination overlap
    // --------------------------------------------------

    char overlapping[] = "Programming";

    // strcpy() does not support overlapping source
    // and destination regions.
    //
    // Expected outcome:
    // Undefined behavior. It may appear to work or
    // produce unexpected results.
    //
    // Use memmove() for overlapping memory regions.
    //
    // strcpy(overlapping + 3, overlapping);

    return 0;
}
