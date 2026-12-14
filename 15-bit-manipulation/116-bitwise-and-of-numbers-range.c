/*
 * 116. Bitwise AND of Numbers Range (Medium)
 * Topics: Bit Manipulation
 *
 * Given m and n (m <= n), print the bitwise AND of every integer
 * from m to n inclusive.
 *
 * Input: two integers m and n.
 * Example:
 *   Input: 5 7
 *   Output: 4
 *   Explanation: 5(101) & 6(110) & 7(111) = 4(100).
 * Constraints: 0 <= m <= n <= 2^31 - 1
 *
 * Pattern: common-prefix shift — while m < n, shift both right and
 * count the shifts; bits that differ (and everything below them) die.
 * Hint: AND-ing a consecutive range keeps only the shared high bits.
 *
 * Solved — shift-to-common-prefix, O(bits).
 */

#include <stdio.h>

int main(void) {
    unsigned int m, n;

    printf("Enter m and n: ");
    if (scanf("%u %u", &m, &n) != 2 || m > n) {
        printf("Invalid input (need m <= n).\n");
        return 1;
    }
    int shift = 0;
    while (m < n) {
        m >>= 1;
        n >>= 1;
        shift++;
    }
    printf("%u\n", m << shift);
    return 0;
}
