/*
 * 018. Rotate Array (Medium)
 * Input: n, n integers, k. Rotate the array to the right by k steps
 * and print it.
 *
 * Pattern: Reversal algorithm
 * Sample Input:
 * 7
 * 1 2 3 4 5 6 7
 * 3
 * Sample Output:
 * 5 6 7 1 2 3 4
 * Solved — reversal algorithm (reverse all, then the two parts), O(n).
 */

#include <stdio.h>

#define MAX 512

static void reverse_range(int *a, int lo, int hi) {
    while (lo < hi) {
        int t = a[lo];
        a[lo] = a[hi];
        a[hi] = t;
        lo++;
        hi--;
    }
}

int main(void) {
    int a[MAX], n, k, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            printf("\nInvalid input.\n");
            return 1;
        }
    }
    printf("Enter k (steps to rotate right): ");
    if (scanf("%d", &k) != 1 || k < 0) {
        printf("Invalid k.\n");
        return 1;
    }
    k %= n;
    reverse_range(a, 0, n - 1);
    reverse_range(a, 0, k - 1);
    reverse_range(a, k, n - 1);
    for (i = 0; i < n; i++) printf("%s%d", i ? " " : "", a[i]);
    printf("\n");
    return 0;
}
