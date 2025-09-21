//
// Created by neerajk on 7/8/25.
//


#include <stdio.h>
#include <stdlib.h>


#define MAX_TOKENS 100

typedef struct {
    double data[MAX_TOKENS];
    int top;
} EvalStack;

void push(EvalStack *s, double value) {
    s->data[++s->top] = value;
}

double pop(EvalStack *s) {
    if (s->top < 0) {
        printf("Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return s->data[s->top--];
}

double peek(EvalStack *s) {
    return s->data[s->top];
}

typedef enum {
    NUMBER,
    OPERATOR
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


double eval_postfix(TokenList postfix) {
    EvalStack stack = {.top = -1};

    for (int i = 0; i < postfix.size; i++) {
        Token t = postfix.data[i];
        printf("Token | Type: %s, Value: %.2f, Operator: %c\n",
               t.type == NUMBER ? "NUMBER" : "OPERATOR",
               t.value,
               t.op);

        if (t.type == NUMBER) {
            push(&stack, t.value);
        } else if (t.type == OPERATOR) {
            double b = pop(&stack);
            printf("b : %.2f\n", b);
            double a = pop(&stack);
            printf("a : %.2f\n", a);

            double result;

            switch (t.op) {
                case '+':
                    result = a + b;
                    break;
                case '-':
                    result = a - b;
                    break;
                case 'x':
                    result = a * b;
                    break;
                case '/':
                    if (b == 0) {
                        printf("Division by zero\n");
                        exit(EXIT_FAILURE);
                    }
                    result = a / b;
                    break;

                default:
                    printf("Unknown operator: %c\n", t.op);
                    exit(EXIT_FAILURE);
            }
            push(&stack, result);
        }
        printf("Peek: %.2f\n", peek(&stack));
    }

    if (stack.top != 0) {
        printf("Invalid postfix expression\n");
        exit(EXIT_FAILURE);
    }

    return pop(&stack);
}

int main(int argc, char *argv[]) {
    TokenList postfix = {
        .data = {
            {NUMBER, 3}, {NUMBER,4},
            {NUMBER,2},{OPERATOR,0, 'x'},
            {OPERATOR,0,'+'}
        },
        .size = 5
    };

    double result = eval_postfix(postfix);
    printf("Result: %.2f\n", result);
}