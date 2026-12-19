#include <stdio.h>
#include <stdbool.h>

#define INPUT_LENGTH 1000

typedef enum {
    INT,
    OP
} TokenType;

typedef struct {
    TokenType type;
    union {
        int int_value;
        char op;
    } value;
} Token;

int current_pos = 0;
Token current_token;

bool is_digit(char c) {
    return (c >= '0' && c <= '9');
}

void get_next_token(char *text) {
    char c = text[current_pos];

    // if this character is a digit, it is an INT token; else it is OP token
    if (is_digit(c)) {
        current_token = (Token) {
            .type = (INT),
            .value = {
                .int_value = c - '0'
            }
        };
    } else {
        current_token = (Token) {
            .type = (OP),
            .value = {
                .op = c
            }
        };
    }
}

void interpret(char *text) {
    // from the input text, create tokens --> tokenizer (read from text to tokens)
    get_next_token(text);

    char c;
    while ((c = *text) != '\0') {
        printf("%c\n", c);
        text++;
    }
}
 
int main() {
    char s[INPUT_LENGTH];
    printf("Initializing interpreter...\n");

    // we will allocate in stack, no need to allocate memory
    while (true) {
        //getc(stdin); //getchar() is equivalent as it directly gets from standard input
        printf(">>> ");
        fgets(s, INPUT_LENGTH, stdin); // stop reading EOF or new line

        interpret(s);
    }
}

