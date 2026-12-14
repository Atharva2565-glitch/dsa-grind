/*
 * 113. Counting Bits (Medium)
 * Topics: Dynamic Programming, Bit Manipulation
 *
 * For every integer from 0 to n, print how many 1 bits it has, in
 * order, separated by spaces.
 *
 * Input: one integer n.
 * Example:
 *   Input: 4
 *   Output: 0 1 1 2 1
 *   Explanation: 0=0, 1=1, 2=10, 3=11, 4=100 in binary.
 * Constraints: 0 <= n <= 10^5
 *
 * Pattern: bits[i] = bits[i >> 1] + (i & 1) — drop the last bit,
 * reuse the answer for the number that remains.
 * Hint: this turns an O(n log n) job into O(n) with one DP array.
 *
 * Solved — one-array DP over i>>1, O(n) time and space.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 100000) {
        printf("Invalid n.\n");
        return 1;
    }
    int *bits = (int *)calloc((size_t)(n + 1), sizeof(int));
    if (!bits) {
        printf("Out of memory.\n");
        return 1;
    }
    for (i = 1; i <= n; i++) {
        bits[i] = bits[i >> 1] + (i & 1);
    }
    for (i = 0; i <= n; i++) {
        printf("%s%d", i ? " " : "", bits[i]);
    }
    printf("\n");
    free(bits);
    return 0;
}
