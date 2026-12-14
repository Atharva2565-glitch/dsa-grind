/*
 * 043. Minimum Size Subarray Sum (Medium)
 * Input: target, n, then n positive integers. Print the minimal length
 * of a subarray with sum >= target, or 0.
 *
 * Pattern: Sliding window (all values positive)
 * Sample Input:
 * 7
 * 6
 * 2 3 1 2 4 3
 * Sample Output:
 * 2
 * Solved — sliding window (all values positive), O(n).
 */

#include <stdio.h>
#include <limits.h>

#define MAX 512

int main(void) {
    int a[MAX], n, i, target;

    printf("Enter target: ");
    if (scanf("%d", &target) != 1) {
        printf("Invalid target.\n");
        return 1;
    }
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }

    int best = INT_MAX, lo = 0;
    long long sum = 0;
    for (i = 0; i < n; i++) {
        sum += a[i];
        while (sum >= target) {
            int len = i - lo + 1;
            if (len < best) best = len;
            sum -= a[lo];
            lo++;
        }
    }
    printf("%d\n", best == INT_MAX ? 0 : best);
    return 0;
}
