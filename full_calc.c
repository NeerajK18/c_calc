// Created by neerajk on 7/8/25.
// Evaluates natural arithmetic express using shunting yard algorithm with tokeniser

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>


#define MAX_TOKENS 100

typedef enum {
    NUMBER,
    OPERATOR,
    PARENT_LEFT,
    PARENT_RIGHT,
    UNARY_MINUS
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

int precedence(char op) {
    if (op == '+' || op == '-') {
        return 1;
    }
    if (op == 'x' || op == '/' || op == '%') {
        return 2;
    }
    if (op == '^') {
        return 3;
    }
    return 0; // For any other operator, return 0
}

int is_operator(char c) {
    printf("is operator: %c\n", c);
    return (c == '+' || c == '-' || c == 'x' || c == '/' || c == '%' || c == '^' || c == '%');
}

TokenList tokenize(const char *s) {
    TokenList tokens = {.size = 0};
    int i = 0;
    while (s[i] != '\0') {
        if (isspace(s[i])) {
            i++;
        } else if (isdigit(s[i]) || s[i] == '.') {
            char *endptr;
            const double val = strtod(&s[i], &endptr);
            tokens.data[tokens.size++] = (Token){NUMBER, val, 0};
            i = endptr - s;
            // while (isdigit(s[i]) || s[i] == '.') {
            //     i++;
            // }
        } else if (is_operator(s[i])) {
            char op = s[i];
            if (op == '-' && (tokens.size == 0 || tokens.data[tokens.size - 1].type == OPERATOR || tokens.data[
                                  tokens.size - 1].type == PARENT_LEFT)) {
                tokens.data[tokens.size++] = (Token){UNARY_MINUS, 0, '-'};
            } else {
                tokens.data[tokens.size++] = (Token){OPERATOR, 0, op};
            }
            i++;
        } else if (s[i] == '(') {
            tokens.data[tokens.size++] = (Token){PARENT_LEFT, 0, 0};
            i++;
        } else if (s[i] == ')') {
            tokens.data[tokens.size++] = (Token){PARENT_RIGHT, 0, 0};
            i++;
        } else {
            printf("Unknown character: %c\n", s[i]);
            exit(EXIT_FAILURE);
        }
    }
    return tokens;
}


// ------------------- Shunting Yard Algorithm -------------------

typedef struct {
    Token data[MAX_TOKENS];
    int top;
} TokenStack;

void push(TokenStack *s, Token token) {
    s->data[++s->top] = token;
}

Token pop(TokenStack *s) {
    return s->data[s->top--];
}

Token peek(TokenStack *s) {
    return s->data[s->top];
}

int is_empty(TokenStack *s) {
    return s->top == -1;
}

TokenList shunting_yard(TokenList infix) {
    TokenStack op_stack = {.top = -1};
    TokenList output = {.size = 0};

    for (int i = 0; i < infix.size; i++) {
        Token t = infix.data[i];

        if (t.type == NUMBER) {
            output.data[output.size++] = t;
        } else if (t.type == OPERATOR) {
            while (!is_empty(&op_stack) &&
                   op_stack.data[op_stack.top].type == OPERATOR &&
                   precedence(op_stack.data[op_stack.top].op) >= precedence(t.op)) {
                output.data[output.size++] = pop(&op_stack);
            }
            push(&op_stack, t);
        } else if (t.type == PARENT_LEFT) {
            push(&op_stack, t);
        } else if (t.type == PARENT_RIGHT) {
            while (!is_empty(&op_stack) &&
                   peek(&op_stack).type != PARENT_LEFT) {
                output.data[output.size++] = pop(&op_stack);
            }

            if (is_empty(&op_stack)) {
                printf("Mismatched parentheses\n");
                exit(EXIT_FAILURE);
            }
            pop(&op_stack); // Pop the left parenthesis
        } else if (t.type == UNARY_MINUS) {
            push(&op_stack, t);
        }
    }

    while (!is_empty(&op_stack)) {
        if (peek(&op_stack).type == PARENT_LEFT) {
            printf("Mismatched parentheses\n");
            exit(EXIT_FAILURE);
        }
        output.data[output.size++] = pop(&op_stack);
    }

    return output;
}


// ---------------------------------- Postfix Evaluator ----------------------------------

typedef struct {
    double data[MAX_TOKENS];
    int top;
} EvalStack;

void eval_push(EvalStack *s, double value) {
    s->data[++s->top] = value;
}

double eval_pop(EvalStack *s) {
    if (s->top < 0) {
        printf("Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return s->data[s->top--];
}

double eval_peek(EvalStack *s) {
    return s->data[s->top];
}


double eval_postfix(TokenList postfix) {
    EvalStack stack = {.top = -1};

    for (int i = 0; i < postfix.size; i++) {
        Token t = postfix.data[i];
        if (t.type == NUMBER) {
            eval_push(&stack, t.value);
        } else if (t.type == UNARY_MINUS) {
            double a = eval_pop(&stack);
            eval_push(&stack, -a);
        } else if (t.type == OPERATOR) {
            const double b = eval_pop(&stack);
            const double a = eval_pop(&stack);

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
                case '^':
                    result = pow(a, b);
                    break;
                case '%':
                    result = (int) a % (int) b;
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
            eval_push(&stack, result);
        }
    }

    if (stack.top != 0) {
        printf("Invalid postfix expression\n");
        exit(EXIT_FAILURE);
    }

    return eval_pop(&stack);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s [expression]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    TokenList tokens = tokenize(argv[1]);
    printf("Expression :\n");
    for (int i = 0; i < tokens.size; i++) {
        printf("value : %.2f\n", tokens.data[i].value);
        printf("op : %c\n", tokens.data[i].op);
        printf("type : %c\n", tokens.data[i].type);
    }
    //
    TokenList postfix = shunting_yard(tokens);

    double result = eval_postfix(postfix);
    printf("Result : %f\n", result);
    return 0;
}
