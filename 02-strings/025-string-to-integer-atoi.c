/*
 * 025. String to Integer (atoi) (Medium)
 * Input: one line. Implement atoi: skip leading spaces, optional sign,
 * digits until a non-digit; clamp to signed 32-bit range. Print the
 * integer.
 *
 * Pattern: Parsing state machine with clamping
 * Sample Input:
 *   -42abc
 * Sample Output:
 * -42
 * Solved — parsing state machine with 32-bit clamping, O(n).
 */

#include <stdio.h>
#include <ctype.h>
#include <limits.h>

int main(void) {
    char s[4096];
    printf("Enter a string: ");
    if (!fgets(s, sizeof(s), stdin)) {
        printf("Invalid input.\n");
        return 1;
    }

    int i = 0;
    while (s[i] == ' ' || s[i] == '\t') i++;
    int sign = 1;
    if (s[i] == '-' || s[i] == '+') {
        sign = (s[i] == '-') ? -1 : 1;
        i++;
    }
    long long limit = (sign < 0) ? -(long long)INT_MIN : (long long)INT_MAX;
    long long value = 0;
    int any_digit = 0;
    while (isdigit((unsigned char)s[i])) {
        any_digit = 1;
        value = value * 10 + (s[i] - '0');
        if (value > limit) {
            printf("%d\n", sign < 0 ? INT_MIN : INT_MAX);
            return 0;
        }
        i++;
    }
    if (!any_digit) {
        printf("0\n");
        return 0;
    }
    printf("%d\n", (int)(sign * value));
    return 0;
}
