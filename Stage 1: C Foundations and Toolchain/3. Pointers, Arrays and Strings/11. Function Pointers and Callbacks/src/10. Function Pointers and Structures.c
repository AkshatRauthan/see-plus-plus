#include <stdio.h>

/*
 * Function pointer typedefs.
 *
 * Each typedef describes a function signature that can be stored
 * inside a structure.
 */
typedef void (*PrintFunction)(void *self);
typedef void (*UpdateFunction)(void *self, int value);
typedef int (*GetValueFunction)(const void *self);

/*
 * A structure containing both data and function pointers.
 *
 * The function pointers act like methods associated with this
 * particular structure.
 */
typedef struct {
    int value;

    PrintFunction print;
    UpdateFunction update;
    GetValueFunction get_value;
} Counter;

/*
 * Prints the current counter value.
 *
 * The void pointer allows this callback to use a generic interface.
 * It is converted back to Counter * inside the function.
 */
void CounterPrint(void *self) {
    Counter *counter = self;

    if (counter == NULL) {
        return;
    }

    printf("Counter value: %d\n", counter->value);
}

/*
 * Updates the counter value.
 */
void CounterUpdate(void *self, int value) {
    Counter *counter = self;

    if (counter == NULL) {
        return;
    }

    counter->value = value;
}

/*
 * Returns the current counter value.
 *
 * A const pointer prevents this function from modifying the counter.
 */
int CounterGetValue(const void *self) {
    const Counter *counter = self;

    if (counter == NULL) {
        return 0;
    }

    return counter->value;
}

/*
 * Initializes a Counter structure.
 *
 * The structure receives its initial value and the functions
 * that operate on it.
 */
void CounterInitialize(Counter *counter, int initial_value) {
    if (counter == NULL) {
        return;
    }

    counter->value = initial_value;
    counter->print = CounterPrint;
    counter->update = CounterUpdate;
    counter->get_value = CounterGetValue;
}

/*
 * A second structure with a different implementation.
 *
 * It uses the same function pointer interface but represents
 * a different kind of object.
 */
typedef struct {
    int balance;

    PrintFunction print;
    UpdateFunction update;
    GetValueFunction get_value;
} Account;

/*
 * Account-specific implementations.
 */
void AccountPrint(void *self) {
    Account *account = self;

    if (account == NULL) {
        return;
    }

    printf("Account balance: %d\n", account->balance);
}

void AccountUpdate(void *self, int value) {
    Account *account = self;

    if (account == NULL) {
        return;
    }

    account->balance += value;
}

int AccountGetValue(const void *self) {
    const Account *account = self;

    if (account == NULL) {
        return 0;
    }

    return account->balance;
}

void AccountInitialize(Account *account, int initial_balance) {
    if (account == NULL) {
        return;
    }

    account->balance = initial_balance;
    account->print = AccountPrint;
    account->update = AccountUpdate;
    account->get_value = AccountGetValue;
}

int main(void) {
    Counter counter;
    Account account;

    CounterInitialize(&counter, 10);
    AccountInitialize(&account, 500);

    printf("=== Counter ===\n");

    /* Invoke functions through the structure's function pointers. */
    counter.print(&counter);

    counter.update(&counter, 25);
    counter.print(&counter);

    printf("Retrieved value: %d\n", counter.get_value(&counter));

    printf("\n=== Account ===\n");

    account.print(&account);

    /* AccountUpdate adds the supplied amount to the balance. */
    account.update(&account, 150);
    account.print(&account);

    printf("Retrieved balance: %d\n", account.get_value(&account));

    return 0;
}
