//
// Created by neerajk on 7/6/25.
//


#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_TOKENS 100

typedef enum {
    NUMBER,
    OPERATOR,
    PAREN_LEFT,
    PAREN_RIGHT
} TokenType;

typedef struct {
    TokenType type;
    double value;
    char op;
} Token;

typedef struct {
    Token data[MAX_TOKENS];
    int size;
} TokenList;

typedef struct {
    Token data[MAX_TOKENS];
    int top;
} Stack;

void push(Stack *s, Token t) {
    s -> data[++s -> top] = t;
}

Token pop(Stack *s) {
    return s->data[s->top--];
}

Token peek(Stack *s) {
    return s -> data[s->top];
}

int is_empty(Stack *s) {
    return s->top == -1;
}


int main() {
}
