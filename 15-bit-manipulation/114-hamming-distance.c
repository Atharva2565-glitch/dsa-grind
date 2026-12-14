/*
 * 114. Hamming Distance (Easy)
 * Topics: Bit Manipulation
 *
 * Given two integers, print how many bit positions differ between
 * their binary representations.
 *
 * Input: two integers x and y.
 * Example:
 *   Input:
 *   1 4
 *   Output: 2
 *   Explanation: 1 is 0001, 4 is 0100 — two positions differ.
 * Constraints: 0 <= x, y <= 2^31 - 1
 *
 * Pattern: differing bits are exactly the popcount of (x XOR y).
 * Hint: reuse Brian Kernighan's trick from problem 109.
 *
 * Solved — popcount(x ^ y), O(bits).
 */

#include <stdio.h>

int main(void) {
    unsigned int x, y;

    printf("Enter x and y: ");
    if (scanf("%u %u", &x, &y) != 2) {
        printf("Invalid input.\n");
        return 1;
    }
    unsigned int v = x ^ y;
    int count = 0;
    while (v) {
        v &= v - 1;
        count++;
    }
    printf("%d\n", count);
    return 0;
}
