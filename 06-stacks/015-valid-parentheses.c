/*
 * 015. Valid Parentheses (Easy) — stack.
 * Checks whether (), [] and {} are balanced and correctly nested.
 *
 * Sample: ([{}]) -> Valid: YES   |   (] -> Valid: NO
 */

#include <stdio.h>
#include <string.h>

#define MAX 512

static char matching(char open) {
    if (open == '(') return ')';
    if (open == '[') return ']';
    if (open == '{') return '}';
    return '\0';
}

int main(void) {
    char s[MAX];
    char stack[MAX];
    int top = -1;
    int i, valid = 1;

    printf("Enter bracket string: ");
    if (scanf("%511s", s) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    for (i = 0; s[i] != '\0' && valid; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            stack[++top] = c;
        } else if (c == ')' || c == ']' || c == '}') {
            if (top < 0 || matching(stack[top]) != c) {
                valid = 0;
            } else {
                top--;
            }
        } else {
            valid = 0;
        }
    }
    if (top != -1) valid = 0;

    printf("Valid: %s\n", valid ? "YES" : "NO");
    return 0;
}
