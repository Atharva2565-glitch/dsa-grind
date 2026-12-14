/*
 * 039. Two Sum II - Sorted Array (Medium)
 * Input: n, n sorted integers, target. Print 1-based indices of the
 * two numbers that add to target.
 *
 * Pattern: Two pointers moving inward
 * Sample Input:
 * 4
 * 2 7 11 15
 * 9
 * Sample Output:
 * 1 2
 * Solved — two pointers inward on the sorted array, O(n).
 */

#include <stdio.h>

#define MAX 512

int main(void) {
    int a[MAX], n, target, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }
    printf("Enter target: ");
    if (scanf("%d", &target) != 1) {
        printf("Invalid target.\n");
        return 1;
    }

    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int sum = a[lo] + a[hi];
        if (sum == target) {
            printf("%d %d\n", lo + 1, hi + 1);
            return 0;
        } else if (sum < target) {
            lo++;
        } else {
            hi--;
        }
    }
    printf("-1 -1\n");
    return 0;
}
