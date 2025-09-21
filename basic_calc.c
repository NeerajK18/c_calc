//
// Created by neerajk on 7/7/25.
//
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Usage: calc <num1> <operator> <num2> [<op> <num> ...]\n");
    }

    double result = atof(argv[1]);
    printf("result = %f\n", result);
    for (int i = 2; i < argc; i += 2) {
        char op = argv[i][0];
        printf("%c\n", op);
        double next = atof(argv[i + 1]);
        printf("%f\n", next);

        switch (op) {
            case '+': result += next;
                break;
            case '-': result -= next;
                break;
            case 'x': result *= next;
                break;
            case '/':
                if (next == 0) {
                    printf("Error: Division by zero\n");
                    return 1;
                }
                result /= next;
                break;

            default:
                printf("Unknown operator: %c\n", op);
                return 1;
        }
    }

    printf("Result: %.2f\n", result);
    return 0;
}
