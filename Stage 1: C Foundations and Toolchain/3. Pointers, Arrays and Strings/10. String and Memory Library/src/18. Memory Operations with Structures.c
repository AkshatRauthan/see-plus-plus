#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>

// A simple structure containing different member types.
typedef struct {
    char code;
    int value;
    double measurement;
} Sensor;

// A structure containing a pointer.
typedef struct {
    char name[32];
    int *data;
} Record;

// A structure used to demonstrate member-wise comparison.
typedef struct {
    int id;
    int score;
} Student;

// Prints the object representation of a memory region.
void PrintBytes(const void *memory, size_t size) {
    const unsigned char *bytes = memory;

    for (size_t i = 0; i < size; i++) {
        printf("%02X ", (unsigned int)bytes[i]);
    }

    printf("\n");
}

// Initializes structure members individually.
void InitializeSensor(Sensor *sensor,
                      char code,
                      int value,
                      double measurement) {
    sensor->code = code;
    sensor->value = value;
    sensor->measurement = measurement;
}

int main(void) {
    // 1. Initialize a structure normally.
    Sensor first = {
        .code = 'A',
        .value = 100,
        .measurement = 25.5
    };

    printf("1. Original structure: %c, %d, %.1f\n",
           first.code,
           first.value,
           first.measurement);

    // 2. Copy a complete structure using assignment.
    Sensor second = first;

    printf("2. Structure assignment: %c, %d, %.1f\n",
           second.code,
           second.value,
           second.measurement);

    // 3. Copy a complete structure using memcpy().
    Sensor third;

    memcpy(&third, &first, sizeof first);

    printf("3. Structure memcpy: %c, %d, %.1f\n",
           third.code,
           third.value,
           third.measurement);

    // 4. Modify the copied structure.
    third.value = 200;

    printf("4. Modified copy: %d\n", third.value);
    printf("   Original remains: %d\n", first.value);

    // 5. Inspect the structure's total size.
    printf("5. Structure size: %zu bytes\n", sizeof first);

    printf("   code offset: %zu\n",
           offsetof(Sensor, code));

    printf("   value offset: %zu\n",
           offsetof(Sensor, value));

    printf("   measurement offset: %zu\n",
           offsetof(Sensor, measurement));

    // 6. Inspect the structure's object representation.
    printf("6. Structure bytes: ");
    PrintBytes(&first, sizeof first);

    // 7. Zero the structure's entire object representation.
    Sensor zeroed;

    memset(&zeroed, 0, sizeof zeroed);

    printf("7. Zeroed structure: %c, %d, %.1f\n",
           zeroed.code,
           zeroed.value,
           zeroed.measurement);

    // 8. Initialize members using a dedicated function.
    Sensor initialized;

    InitializeSensor(&initialized, 'B', 250, 18.75);

    printf("8. Function initialization: %c, %d, %.2f\n",
           initialized.code,
           initialized.value,
           initialized.measurement);

    // 9. Copy only one member.
    Sensor partial = first;

    memcpy(&partial.value, &second.value, sizeof partial.value);

    printf("9. Partial member copy: %d\n", partial.value);
    printf("   Other member: %c\n", partial.code);

    // 10. Demonstrate a shallow structure copy.
    int original_data = 500;

    Record original_record = {
        .name = "Original",
        .data = &original_data
    };

    Record copied_record;

    memcpy(&copied_record,
           &original_record,
           sizeof original_record);

    printf("10. Copied record name: %s\n",
           copied_record.name);

    printf("    Original pointed value: %d\n",
           *original_record.data);

    printf("    Copied pointed value: %d\n",
           *copied_record.data);

    // Both structures contain the same pointer value.
    printf("    Same pointer: %s\n",
           copied_record.data == original_record.data
               ? "Yes"
               : "No");

    // 11. Modify data through the copied pointer.
    *copied_record.data = 900;

    printf("11. Original data after modification: %d\n",
           original_data);

    // 12. Compare structures by their member values.
    Student student_a = {
        .id = 1,
        .score = 95
    };

    Student student_b = {
        .id = 1,
        .score = 95
    };

    if (student_a.id == student_b.id &&
        student_a.score == student_b.score) {
        printf("12. Students have equal member values\n");
    }

    // 13. Demonstrate copying a structure containing an array.
    typedef struct {
        char name[16];
        int age;
    } Person;

    Person person_a = {
        .name = "Alice",
        .age = 25
    };

    Person person_b;

    memcpy(&person_b, &person_a, sizeof person_a);

    // Arrays inside structures are copied as part of the
    // complete structure representation.
    printf("13. Copied person: %s, %d\n",
           person_b.name,
           person_b.age);

    // 14. Copy a structure into a byte buffer.
    unsigned char buffer[sizeof first];

    memcpy(buffer, &first, sizeof first);

    printf("14. Structure copied into byte buffer: ");
    PrintBytes(buffer, sizeof buffer);

    /*
    // DANGEROUS EXAMPLE — do not execute:

    Record source = {
        .name = "Example",
        .data = NULL
    };

    Record destination;

    memcpy(&destination, &source, sizeof source);

    // This copy is valid, but it is shallow.
    //
    // If source.data pointed to dynamically allocated memory,
    // destination.data would point to the same allocation.
    //
    // Freeing that allocation through both structures would
    // cause a double free.
    //
    // Copying a pointer does not duplicate the pointed-to data.
    */

    /*
    // ANOTHER DANGEROUS EXAMPLE — do not execute:

    Sensor *sensor = NULL;

    memset(sensor, 0, sizeof *sensor);

    // RESULT:
    // Undefined behavior.
    //
    // memset() attempts to write through a null pointer.
    // This may trigger AddressSanitizer or cause a segfault.
    */

    return 0;
}
