#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

#define INITIAL_WORD_CAPACITY 4
#define INITIAL_TOKEN_CAPACITY 16

typedef struct {
    char **words;
    size_t count;
    size_t capacity;
} WordList;

/*
 * Releases every individual word and the array containing
 * the word pointers.
 */
static void FreeWordList(WordList *list) {
    if (list == NULL) {
        return;
    }

    for (size_t i = 0; i < list->count; i++) {
        free(list->words[i]);
    }

    free(list->words);

    list->words = NULL;
    list->count = 0;
    list->capacity = 0;
}

/*
 * Adds a completed token to the word list.
 */
static int AddWord(WordList *list, const char *token, size_t length) {
    if (list == NULL || token == NULL || length == 0) {
        return -1;
    }

    /*
     * Grow the pointer array when it becomes full.
     */
    if (list->count == list->capacity) {
        size_t new_capacity;

        if (list->capacity == 0) {
            new_capacity = INITIAL_WORD_CAPACITY;
        } else {
            if (list->capacity > SIZE_MAX / 2) {
                return -1;
            }

            new_capacity = list->capacity * 2;
        }

        if (new_capacity > SIZE_MAX / sizeof(*list->words)) {
            return -1;
        }

        char **temporary = realloc(
            list->words,
            new_capacity * sizeof(*list->words)
        );

        if (temporary == NULL) {
            return -1;
        }

        list->words = temporary;
        list->capacity = new_capacity;
    }

    /*
     * Allocate space for the token and its null terminator.
     */
    if (length == SIZE_MAX) {
        return -1;
    }

    char *word = malloc(length + 1);

    if (word == NULL) {
        return -1;
    }

    memcpy(word, token, length);
    word[length] = '\0';

    list->words[list->count++] = word;

    return 0;
}

/*
 * Splits the input text into alphabetic words.
 *
 * The input is processed using its explicit length, so embedded
 * null bytes do not accidentally terminate tokenization.
 */
static int Tokenize(const char *text, size_t length, WordList *list) {
    size_t token_capacity = INITIAL_TOKEN_CAPACITY;
    size_t token_length = 0;

    char *token;

    if (text == NULL || list == NULL) {
        return -1;
    }

    token = malloc(token_capacity);

    if (token == NULL) {
        return -1;
    }

    for (size_t i = 0; i < length; i++) {
        unsigned char character = (unsigned char)text[i];

        if (isalpha(character)) {
            /*
             * Reserve one byte for the token's null terminator.
             */
            if (token_length >= token_capacity - 1) {
                if (token_capacity > SIZE_MAX / 2) {
                    free(token);
                    return -1;
                }

                size_t new_capacity = token_capacity * 2;

                char *temporary = realloc(token, new_capacity);

                if (temporary == NULL) {
                    free(token);
                    return -1;
                }

                token = temporary;
                token_capacity = new_capacity;
            }

            token[token_length++] = (char)character;
        } else if (token_length > 0) {
            /*
             * A delimiter marks the end of the current word.
             */
            if (AddWord(list, token, token_length) != 0) {
                free(token);
                return -1;
            }

            token_length = 0;
        }
    }

    /*
     * The final word may not be followed by a delimiter.
     * Process it after the loop.
     */
    if (token_length > 0) {
        if (AddWord(list, token, token_length) != 0) {
            free(token);
            return -1;
        }
    }

    free(token);

    return 0;
}

int main(void) {
    const char *text =
        "C programming is interesting! "
        "C provides powerful memory control. "
        "Pointers, arrays, and strings.";

    WordList list = {0};

    if (Tokenize(text, strlen(text), &list) != 0) {
        fprintf(stderr, "Error: Tokenization failed.\n");
        FreeWordList(&list);
        return EXIT_FAILURE;
    }

    printf("Extracted words: %zu\n\n", list.count);

    for (size_t i = 0; i < list.count; i++) {
        printf("%zu: %s\n", i + 1, list.words[i]);
    }

    FreeWordList(&list);

    return EXIT_SUCCESS;
}
