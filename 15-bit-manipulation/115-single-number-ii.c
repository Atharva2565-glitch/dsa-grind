/*
 * 115. Single Number II (Medium)
 * Topics: Array, Bit Manipulation
 *
 * Every element in the array appears exactly three times, except one
 * element which appears once. Print that single element.
 *
 * Input: n (count of integers), then n integers (may be negative).
 * Example:
 *   Input:
 *   4
 *   2 2 3 2
 *   Output: 3
 * Constraints: 1 <= n <= 3 * 10^4 (this program allows up to 10^5)
 *
 * Pattern: count set bits per position across all numbers; counts
 * mod 3 rebuild the answer bit by bit (works for negatives too,
 * using the two's-complement bit pattern per position).
 * Hint: plain XOR fails here — triples do not cancel with XOR.
 *
 * Solved — per-bit counts mod 3 over the 32-bit patterns, O(32n).
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define MAX 100000

int main(void) {
    static int a[MAX];
    long long bits[32];
    int n, i, b;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    memset(bits, 0, sizeof(bits));
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            printf("\nInvalid input.\n");
            return 1;
        }
        uint32_t ux = (uint32_t)a[i];
        for (b = 0; b < 32; b++) {
            if (ux & (1u << b)) bits[b]++;
        }
    }
    uint32_t ans = 0;
    for (b = 0; b < 32; b++) {
        if (bits[b] % 3 != 0) ans |= (1u << b);
    }
    printf("%d\n", (int32_t)ans);
    return 0;
}
