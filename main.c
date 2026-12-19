#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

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

bool is_add_or_sub_op(char c) {
    return c == '+' || c == '-';
}

// set the current token
void get_next_token(char *text) { 
    while (text[current_pos] == ' ') {
        current_pos++;
    }

    char c = text[current_pos];

    // if this character is a digit, it is an INT token; else it is OP token
    if (is_digit(c)) {
        int cur_number = c - '0'; 
        current_pos++;
        c = text[current_pos];
        while (is_digit(c)) {
            cur_number = cur_number * 10 + c - '0';
            current_pos++;
            c = text[current_pos];
        }
        current_pos--;
        current_token = (Token) {
            .type = (INT),
            .value = {
                .int_value = cur_number
            }
        };
    } else if (is_add_or_sub_op(c)){
        current_token = (Token) {
            .type = (OP),
            .value = {
                .op = c
            }
        };
    } else {
        printf("Invalid character at position %d\n", current_pos);
        exit(-1);
    }
}

char * get_token_type_str(int type) {
    return type == INT ? "INT" : "OP";
}

// represents the token as string in given string s
void token_str(Token token, char *s) {
    char *type_str = get_token_type_str(token.type);
    if (token.type == INT) {
        int value = token.value.int_value;
        sprintf(s, "Token (type=%s, value=%d)", type_str, value);
    } else if (token.type == OP) {
        char op = token.value.op;
        sprintf(s, "Token (type=%s, value=%c)", type_str, op);
    }
}

void parse(int type) {
    if (current_token.type != type) {
        char s[100];
        token_str(current_token, s);
        printf("%s\n", s);
        printf("Syntax error at position %d: Expected token type of type %s, but received type %s\n", current_pos, get_token_type_str(type), get_token_type_str(current_token.type));
        exit(-1);
    }
}

int interpret(char *text) {
    // from the input text, create tokens --> tokenizer (read from text to tokens)
    int result;

    current_pos = 0;
    get_next_token(text);
    parse(INT);

    result = current_token.value.int_value; 

    current_pos++;

    while (text[current_pos] != '\0' && text[current_pos] != '\n') {
        get_next_token(text);
        parse(OP);
        int op = current_token.value.op;

        current_pos++;

        get_next_token(text);
        parse(INT);
        int right = current_token.value.int_value; 

        current_pos++;

        if (op == '+') {
            result += right;
        } else if (op == '-') {
            result -= right;
        }
    }

    return result;
}
 
int main() {
    char s[INPUT_LENGTH];
    printf("Initializing interpreter...\n");

    int result = 0;
    // we will allocate in stack, no need to allocate memory
    while (true) {
        //getc(stdin); //getchar() is equivalent as it directly gets from standard input
        printf(">>> ");
        fgets(s, INPUT_LENGTH, stdin); // stop reading EOF or new line

        result = interpret(s);
        printf("%d\n", result);
    }
}

