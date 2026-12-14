/*
 * 111. Power of Two (Easy)
 * Topics: Math, Bit Manipulation
 *
 * Given an integer, print YES if it is a power of two, else NO.
 * (1, 2, 4, 8, 16, ... are powers of two; 0 and negatives are not.)
 *
 * Input: one integer.
 * Example:
 *   Input: 16
 *   Output: YES
 *   Input: 3
 *   Output: NO
 * Constraints: -2^31 <= n <= 2^31 - 1
 *
 * Pattern: a power of two has exactly one set bit, so n & (n - 1) == 0.
 * Hint: also require n > 0 — zero passes the bit test but is no power.
 *
 * Solved — single-set-bit test, O(1).
 */

#include <stdio.h>

int main(void) {
    long long n;

    printf("Enter an integer: ");
    if (scanf("%lld", &n) != 1) {
        printf("Invalid input.\n");
        return 1;
    }
    printf("%s\n", (n > 0 && (n & (n - 1)) == 0) ? "YES" : "NO");
    return 0;
}
