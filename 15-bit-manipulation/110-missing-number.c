/*
 * 110. Missing Number (Easy)
 * Topics: Math, Bit Manipulation, Array
 *
 * An array holds each number from 0..n exactly once, except one value
 * that is missing. Print the missing number.
 *
 * Input: n (how many integers follow), then n distinct integers, each
 * in the range 0..n, with exactly one value missing.
 * Example:
 *   Input:
 *   4
 *   0 1 3 4
 *   Output: 2
 * Constraints: 1 <= n <= 10^4 (this program allows up to 10^5)
 *
 * Pattern: XOR everything — pairs cancel, the missing number remains.
 * Hint: XOR 0..n together with every array element.
 *
 * Solved — XOR of range and array, O(n) time, O(1) space.
 */

#include <stdio.h>

#define MAX 100000

int main(void) {
    static int a[MAX];
    int n, i, ans;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    ans = n;
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            printf("\nInvalid input.\n");
            return 1;
        }
        ans ^= i ^ a[i];
    }
    printf("%d\n", ans);
    return 0;
}
