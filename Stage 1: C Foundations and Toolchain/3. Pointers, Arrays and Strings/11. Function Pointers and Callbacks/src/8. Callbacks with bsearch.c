#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

// --------------------------------------------------
// 1. Integer comparison callback.
// --------------------------------------------------

// bsearch passes:
// first  -> pointer to the search key
// second -> pointer to the current array element
int CompareInteger(const void *first, const void *second) {
    const int key = *(const int *)first;
    const int element = *(const int *)second;

    if (key < element) {
        return -1;
    }

    if (key > element) {
        return 1;
    }

    return 0;
}

// --------------------------------------------------
// 2. Structure declaration.
// --------------------------------------------------

typedef struct {
    int id;
    char name[32];
    double salary;
} Employee;

// Search employees by ID.
int CompareEmployeeID(const void *first, const void *second) {
    const int key = *(const int *)first;
    const Employee *employee = second;

    if (key < employee->id) {
        return -1;
    }

    if (key > employee->id) {
        return 1;
    }

    return 0;
}

// Search employees by name.
int CompareEmployeeName(const void *first, const void *second) {
    const char *key = first;
    const Employee *employee = second;

    return strcmp(key, employee->name);
}

// --------------------------------------------------
// 3. Search and display helper functions.
// --------------------------------------------------

void SearchInteger(
    const int numbers[],
    size_t count,
    int key
) {
    const int *result = bsearch(
        &key,
        numbers,
        count,
        sizeof(numbers[0]),
        CompareInteger
    );

    if (result != NULL) {
        printf("Found %d at address offset %td\n",
               key,
               result - numbers);
    } else {
        printf("%d was not found.\n", key);
    }
}

void SearchEmployeeByID(
    const Employee employees[],
    size_t count,
    int key
) {
    const Employee *result = bsearch(
        &key,
        employees,
        count,
        sizeof(employees[0]),
        CompareEmployeeID
    );

    if (result != NULL) {
        printf("Found employee: %s (ID: %d)\n",
               result->name,
               result->id);
    } else {
        printf("Employee ID %d was not found.\n", key);
    }
}

void SearchEmployeeByName(
    const Employee employees[],
    size_t count,
    const char *key
) {
    const Employee *result = bsearch(
        key,
        employees,
        count,
        sizeof(employees[0]),
        CompareEmployeeName
    );

    if (result != NULL) {
        printf("Found employee: %s (ID: %d)\n",
               result->name,
               result->id);
    } else {
        printf("Employee %s was not found.\n", key);
    }
}

int main(void) {
    // 1. Search a sorted integer array.
    const int numbers[] = {10, 20, 30, 40, 50, 60, 70};

    const size_t number_count =
        sizeof(numbers) / sizeof(numbers[0]);

    printf("1. Integer searches:\n");

    SearchInteger(numbers, number_count, 40);
    SearchInteger(numbers, number_count, 70);
    SearchInteger(numbers, number_count, 25);

    // 2. Search an integer array containing one element.
    const int single_number[] = {42};

    const int single_key = 42;

    const int *single_result = bsearch(
        &single_key,
        single_number,
        1,
        sizeof(single_number[0]),
        CompareInteger
    );

    printf("\n2. Single-element search: %s\n",
           single_result != NULL ? "Found" : "Not found");

    // 3. Search a sorted employee array by ID.
    const Employee employees[] = {
        {101, "Alice", 72000.0},
        {102, "Bob", 81000.0},
        {103, "Charlie", 65000.0},
        {104, "David", 58000.0},
        {105, "Eve", 90000.0}
    };

    const size_t employee_count =
        sizeof(employees) / sizeof(employees[0]);

    printf("\n3. Employee ID searches:\n");

    SearchEmployeeByID(employees, employee_count, 103);
    SearchEmployeeByID(employees, employee_count, 105);
    SearchEmployeeByID(employees, employee_count, 999);

    // 4. Search employees alphabetically by name.
    //
    // This array is sorted by name, which is the ordering
    // required by CompareEmployeeName.
    const Employee employees_by_name[] = {
        {101, "Alice", 72000.0},
        {102, "Bob", 81000.0},
        {103, "Charlie", 65000.0},
        {104, "David", 58000.0},
        {105, "Eve", 90000.0}
    };

    printf("\n4. Employee name searches:\n");

    SearchEmployeeByName(
        employees_by_name,
        employee_count,
        "Charlie"
    );

    SearchEmployeeByName(
        employees_by_name,
        employee_count,
        "Eve"
    );

    SearchEmployeeByName(
        employees_by_name,
        employee_count,
        "Frank"
    );

    // 5. Searching an empty array.
    const int empty_key = 10;

    const int *empty_result = bsearch(
        &empty_key,
        NULL,
        0,
        sizeof(int),
        CompareInteger
    );

    printf("\n5. Empty array: %s\n",
           empty_result == NULL ? "Not found" : "Found");

    return 0;
}
