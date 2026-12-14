/*
 * 109. Number of 1 Bits (Easy)
 * Topics: Bit Manipulation
 *
 * Given a single unsigned 32-bit integer, count how many of its bits
 * are set to 1 (its population count / Hamming weight), and print it.
 *
 * Input: one unsigned integer in decimal.
 * Example:
 *   Input: 11
 *   Output: 3
 *   Explanation: 11 in binary is 1011 — three bits are set.
 * Constraints: 0 <= n <= 2^32 - 1
 *
 * Pattern: Brian Kernighan — n &= (n - 1) clears the lowest set bit.
 * Hint: each iteration removes exactly one "1" bit, so iterations
 * equals the answer.
 *
 * Solved — Brian Kernighan's bit trick, O(number of set bits).
 */

#include <stdio.h>

int main(void) {
    unsigned long long n;
    int count = 0;

    printf("Enter an unsigned integer: ");
    if (scanf("%llu", &n) != 1 || n > 4294967295ULL) {
        printf("Invalid input.\n");
        return 1;
    }
    while (n) {
        n &= n - 1;
        count++;
    }
    printf("%d\n", count);
    return 0;
}
