#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

// --------------------------------------------------
// 1. Integer comparison callbacks.
// --------------------------------------------------

// Ascending order.
int CompareAscending(const void *first, const void *second) {
    const int first_value = *(const int *)first;
    const int second_value = *(const int *)second;

    if (first_value < second_value) {
        return -1;
    }

    if (first_value > second_value) {
        return 1;
    }

    return 0;
}

// Descending order.
int CompareDescending(const void *first, const void *second) {
    const int first_value = *(const int *)first;
    const int second_value = *(const int *)second;

    if (first_value > second_value) {
        return -1;
    }

    if (first_value < second_value) {
        return 1;
    }

    return 0;
}

// Compare integers by absolute magnitude.
int CompareAbsoluteValue(const void *first, const void *second) {
    const int first_value = *(const int *)first;
    const int second_value = *(const int *)second;

    // Convert to a wider signed type before taking
    // the absolute value, avoiding INT_MIN overflow.
    const long long first_absolute =
        first_value < 0 ? -(long long)first_value : first_value;

    const long long second_absolute =
        second_value < 0 ? -(long long)second_value : second_value;

    if (first_absolute < second_absolute) {
        return -1;
    }

    if (first_absolute > second_absolute) {
        return 1;
    }

    return 0;
}

// --------------------------------------------------
// 2. Structure comparison callbacks.
// --------------------------------------------------

typedef struct {
    int id;
    char name[32];
    double salary;
} Employee;

// Sort employees by ID.
int CompareEmployeeID(const void *first, const void *second) {
    const Employee *first_employee = first;
    const Employee *second_employee = second;

    if (first_employee->id < second_employee->id) {
        return -1;
    }

    if (first_employee->id > second_employee->id) {
        return 1;
    }

    return 0;
}

// Sort employees by salary.
int CompareEmployeeSalary(const void *first, const void *second) {
    const Employee *first_employee = first;
    const Employee *second_employee = second;

    if (first_employee->salary < second_employee->salary) {
        return -1;
    }

    if (first_employee->salary > second_employee->salary) {
        return 1;
    }

    return 0;
}

// Sort employees by name.
int CompareEmployeeName(const void *first, const void *second) {
    const Employee *first_employee = first;
    const Employee *second_employee = second;

    // strcmp returns a negative, zero, or positive value.
    // Its result is suitable for qsort's comparator.
    extern int strcmp(const char *, const char *);

    return strcmp(first_employee->name, second_employee->name);
}

// --------------------------------------------------
// 3. Display functions.
// --------------------------------------------------

void PrintIntegerArray(const int numbers[], size_t count) {
    for (size_t index = 0; index < count; index++) {
        printf("%d ", numbers[index]);
    }

    printf("\n");
}

void PrintEmployees(const Employee employees[], size_t count) {
    for (size_t index = 0; index < count; index++) {
        printf("ID: %d | Name: %-10s | Salary: %.2f\n",
               employees[index].id,
               employees[index].name,
               employees[index].salary);
    }
}

int main(void) {
    // 1. Sort integers in ascending order.
    int ascending[] = {50, 10, 40, 20, 30};
    const size_t integer_count =
        sizeof(ascending) / sizeof(ascending[0]);

    qsort(
        ascending,
        integer_count,
        sizeof(ascending[0]),
        CompareAscending
    );

    printf("1. Ascending: ");
    PrintIntegerArray(ascending, integer_count);

    // 2. Sort integers in descending order.
    int descending[] = {50, 10, 40, 20, 30};

    qsort(
        descending,
        integer_count,
        sizeof(descending[0]),
        CompareDescending
    );

    printf("2. Descending: ");
    PrintIntegerArray(descending, integer_count);

    // 3. Sort using absolute values.
    int absolute_values[] = {-20, 5, -3, 10, -1};

    qsort(
        absolute_values,
        sizeof(absolute_values) / sizeof(absolute_values[0]),
        sizeof(absolute_values[0]),
        CompareAbsoluteValue
    );

    printf("3. Absolute value: ");
    PrintIntegerArray(
        absolute_values,
        sizeof(absolute_values) / sizeof(absolute_values[0])
    );

    // 4. Sort employees by ID.
    Employee employees[] = {
        {103, "Charlie", 65000.0},
        {101, "Alice", 72000.0},
        {104, "David", 58000.0},
        {102, "Bob", 81000.0}
    };

    const size_t employee_count =
        sizeof(employees) / sizeof(employees[0]);

    qsort(
        employees,
        employee_count,
        sizeof(employees[0]),
        CompareEmployeeID
    );

    printf("\n4. Employees by ID:\n");
    PrintEmployees(employees, employee_count);

    // 5. Sort employees by salary.
    qsort(
        employees,
        employee_count,
        sizeof(employees[0]),
        CompareEmployeeSalary
    );

    printf("\n5. Employees by salary:\n");
    PrintEmployees(employees, employee_count);

    // 6. Sort employees alphabetically by name.
    qsort(
        employees,
        employee_count,
        sizeof(employees[0]),
        CompareEmployeeName
    );

    printf("\n6. Employees by name:\n");
    PrintEmployees(employees, employee_count);

    // 7. Sort an array containing duplicate values.
    int duplicates[] = {5, 2, 8, 2, 5, 1, 8};

    const size_t duplicate_count =
        sizeof(duplicates) / sizeof(duplicates[0]);

    qsort(
        duplicates,
        duplicate_count,
        sizeof(duplicates[0]),
        CompareAscending
    );

    printf("\n7. Duplicate values: ");
    PrintIntegerArray(duplicates, duplicate_count);

    // 8. Sorting an empty array requires no comparisons.
    qsort(NULL, 0, sizeof(int), CompareAscending);

    printf("8. Empty array: Sorted successfully.\n");

    return 0;
}
