/*
 * 016. Evaluate Reverse Polish Notation (Medium) — stack.
 * Tokens are numbers (may be negative) or + - * / operators.
 * Division truncates toward zero.
 *
 * Sample: 2 1 + 3 * -> result 9
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 256
#define MAX_STACK 256

int main(void) {
    char tokens[MAX_TOKENS][32];
    long stack[MAX_STACK];
    int top = -1;
    int count, i;

    printf("Enter number of tokens: ");
    if (scanf("%d", &count) != 1 || count <= 0 || count > MAX_TOKENS) {
        printf("Invalid count.\n");
        return 1;
    }
    for (i = 0; i < count; i++) {
        printf("Token %d: ", i + 1);
        if (scanf("%31s", tokens[i]) != 1) {
            printf("Invalid token.\n");
            return 1;
        }
    }

    for (i = 0; i < count; i++) {
        char *t = tokens[i];
        if (strcmp(t, "+") == 0 || strcmp(t, "-") == 0 ||
            strcmp(t, "*") == 0 || strcmp(t, "/") == 0) {
            if (top < 1) {
                printf("Invalid expression: not enough operands.\n");
                return 1;
            }
            long b = stack[top--];
            long a = stack[top--];
            long result;
            if (t[0] == '+') result = a + b;
            else if (t[0] == '-') result = a - b;
            else if (t[0] == '*') result = a * b;
            else {
                if (b == 0) {
                    printf("Invalid expression: division by zero.\n");
                    return 1;
                }
                result = a / b; /* C truncates toward zero */
            }
            stack[++top] = result;
        } else {
            char *end;
            long value = strtol(t, &end, 10);
            if (*end != '\0') {
                printf("Invalid token: %s\n", t);
                return 1;
            }
            stack[++top] = value;
        }
    }

    if (top != 0) {
        printf("Invalid expression: leftover operands.\n");
        return 1;
    }
    printf("Result: %ld\n", stack[0]);
    return 0;
}
