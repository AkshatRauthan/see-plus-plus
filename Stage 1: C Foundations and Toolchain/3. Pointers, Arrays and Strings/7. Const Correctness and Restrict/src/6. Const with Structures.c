#include <stdio.h>

// Structure representing a student.
typedef struct {
    int id;
    float marks;
} Student;

// Accepts a pointer to constant structure data.
// Members can be read but cannot be modified through this pointer.
static void PrintStudent(const Student *student) {
    printf("Student ID: %d\n", student->id);
    printf("Marks: %.2f\n", student->marks);

    // Modifying members through this pointer is prohibited.
    // student->marks = 100.0f; // Compiler error.
}

int main(void) {
    Student student = {
        .id = 101,
        .marks = 85.5f
    };

    // Normal structure access allows modification.
    student.marks = 90.0f;

    printf("Before passing to function:\n");
    PrintStudent(&student);

    // Create a pointer to constant structure data.
    const Student *studentPtr = &student;

    // Reading members through the pointer is allowed.
    printf("\nAccessing through const pointer:\n");
    printf("ID: %d\n", studentPtr->id);
    printf("Marks: %.2f\n", studentPtr->marks);

    // Modifying members through studentPtr is prohibited.
    // studentPtr->marks = 95.0f; // Compiler error.

    // The original structure itself is not const.
    // It can still be modified directly.
    student.marks = 95.0f;

    printf("\nAfter modifying the original structure:\n");
    PrintStudent(studentPtr);

    return 0;
}
