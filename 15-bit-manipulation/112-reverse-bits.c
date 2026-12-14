/*
 * 112. Reverse Bits (Easy)
 * Topics: Bit Manipulation
 *
 * Given a 32-bit unsigned integer (in decimal), reverse its 32 bits
 * and print the resulting value in decimal.
 *
 * Input: one unsigned integer, 0 <= n <= 2^32 - 1.
 * Example:
 *   Input: 43261596
 *   Output: 964176192
 *   Explanation: 43261596 is 00000010110010011101011001101001 in
 *   binary; reversed it is 10010110011010111110010001011000.
 * Constraints: the input fits in an unsigned 32-bit integer.
 *
 * Pattern: read the lowest bit, append it to the result from the top.
 * Hint: do exactly 32 rounds — leading zeros are bits too.
 *
 * Solved — bit-by-bit reversal over 32 rounds, O(32) = O(1).
 */

#include <stdio.h>
#include <stdint.h>

int main(void) {
    unsigned long long input;
    uint32_t n, rev = 0;

    printf("Enter an unsigned 32-bit integer: ");
    if (scanf("%llu", &input) != 1 || input > 4294967295ULL) {
        printf("Invalid input.\n");
        return 1;
    }
    n = (uint32_t)input;
    for (int i = 0; i < 32; i++) {
        rev = (rev << 1) | (n & 1u);
        n >>= 1;
    }
    printf("%llu\n", (unsigned long long)rev);
    return 0;
}
