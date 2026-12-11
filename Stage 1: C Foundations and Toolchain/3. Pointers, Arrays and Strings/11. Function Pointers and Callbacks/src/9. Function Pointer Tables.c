#include <stdio.h>
#include <string.h>
#include <stddef.h>

// Every command handler uses this function signature.
typedef void (*CommandHandler)(void);

// --------------------------------------------------
// Command handler implementations.
// --------------------------------------------------

void ShowHelp(void) {
    printf("Available commands: help, status, version, exit\n");
}

void ShowStatus(void) {
    printf("System status: Running\n");
}

void ShowVersion(void) {
    printf("Application version: 1.0.0\n");
}

void ExitApplication(void) {
    printf("Exit command selected.\n");
}

void UnknownCommand(void) {
    printf("Unknown command.\n");
}

// --------------------------------------------------
// 1. Basic function pointer table.
// --------------------------------------------------

typedef struct {
    const char *name;
    CommandHandler handler;
} Command;

// --------------------------------------------------
// 2. Command table.
// --------------------------------------------------

const Command commands[] = {
    {"help", ShowHelp},
    {"status", ShowStatus},
    {"version", ShowVersion},
    {"exit", ExitApplication}
};

const size_t command_count =
    sizeof(commands) / sizeof(commands[0]);

// --------------------------------------------------
// 3. Find and execute a command.
// --------------------------------------------------

void ExecuteCommand(const char *name) {
    if (name == NULL) {
        printf("Error: Command name is NULL.\n");
        return;
    }

    for (size_t index = 0; index < command_count; index++) {
        if (strcmp(name, commands[index].name) == 0) {
            commands[index].handler();
            return;
        }
    }

    UnknownCommand();
}

// --------------------------------------------------
// 4. Numeric operation dispatch table.
// --------------------------------------------------

typedef int (*BinaryOperation)(int, int);

int Add(int first, int second) {
    return first + second;
}

int Subtract(int first, int second) {
    return first - second;
}

int Multiply(int first, int second) {
    return first * second;
}

int Divide(int first, int second) {
    if (second == 0) {
        printf("Error: Division by zero.\n");
        return 0;
    }

    return first / second;
}

typedef struct {
    char symbol;
    BinaryOperation operation;
} ArithmeticEntry;

const ArithmeticEntry arithmetic_table[] = {
    {'+', Add},
    {'-', Subtract},
    {'*', Multiply},
    {'/', Divide}
};

const size_t arithmetic_count =
    sizeof(arithmetic_table) / sizeof(arithmetic_table[0]);

BinaryOperation FindOperation(char symbol) {
    for (size_t index = 0; index < arithmetic_count; index++) {
        if (arithmetic_table[index].symbol == symbol) {
            return arithmetic_table[index].operation;
        }
    }

    return NULL;
}

// --------------------------------------------------
// 5. Execute arithmetic using the dispatch table.
// --------------------------------------------------

void ExecuteArithmetic(char symbol, int first, int second) {
    BinaryOperation operation = FindOperation(symbol);

    if (operation == NULL) {
        printf("Unsupported operator: %c\n", symbol);
        return;
    }

    printf("%d %c %d = %d\n",
           first,
           symbol,
           second,
           operation(first, second));
}

// --------------------------------------------------
// 6. Numeric command dispatch table.
// --------------------------------------------------

void HandleCommandZero(void) {
    printf("Numeric command zero executed.\n");
}

void HandleCommandOne(void) {
    printf("Numeric command one executed.\n");
}

void HandleCommandTwo(void) {
    printf("Numeric command two executed.\n");
}

const CommandHandler numeric_commands[] = {
    HandleCommandZero,
    HandleCommandOne,
    HandleCommandTwo
};

const size_t numeric_command_count =
    sizeof(numeric_commands) / sizeof(numeric_commands[0]);

void ExecuteNumericCommand(size_t command_id) {
    if (command_id >= numeric_command_count) {
        printf("Invalid command ID: %zu\n", command_id);
        return;
    }

    numeric_commands[command_id]();
}

// --------------------------------------------------
// Main function.
// --------------------------------------------------

int main(void) {
    // 1. Execute commands by name.
    printf("1. Command dispatch:\n");

    ExecuteCommand("help");
    ExecuteCommand("status");
    ExecuteCommand("version");
    ExecuteCommand("exit");

    // 2. Try an unknown command.
    printf("\n2. Unknown command:\n");
    ExecuteCommand("restart");

    // 3. Try a NULL command name.
    printf("\n3. NULL command:\n");
    ExecuteCommand(NULL);

    // 4. Execute arithmetic using a dispatch table.
    printf("\n4. Arithmetic dispatch:\n");

    ExecuteArithmetic('+', 10, 5);
    ExecuteArithmetic('-', 10, 5);
    ExecuteArithmetic('*', 10, 5);
    ExecuteArithmetic('/', 20, 5);

    // 5. Try an unsupported operator.
    printf("\n5. Unsupported arithmetic:\n");
    ExecuteArithmetic('%', 10, 5);

    // 6. Execute commands using numeric identifiers.
    printf("\n6. Numeric command dispatch:\n");

    ExecuteNumericCommand(0);
    ExecuteNumericCommand(1);
    ExecuteNumericCommand(2);

    // 7. Test an invalid numeric command.
    printf("\n7. Invalid numeric command:\n");
    ExecuteNumericCommand(10);

    return 0;
}
