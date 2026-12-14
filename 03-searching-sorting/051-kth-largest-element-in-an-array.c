/*
 * 051. Kth Largest Element in an Array (Medium)
 * Input: n, n integers, k. Print the kth largest element (duplicates
 * count as separate).
 *
 * Pattern: Quickselect (or heap / sort as starter)
 * Sample Input:
 * 6
 * 3 2 1 5 6 4
 * 2
 * Sample Output:
 * 5
 * Solved — quickselect: partition around a pivot, recurse one side, O(n) avg.
 */

#include <stdio.h>

#define MAX 512

static int quickselect(int *a, int lo, int hi, int target_idx) {
    while (lo < hi) {
        int pivot = a[hi];
        int i = lo;
        for (int j = lo; j < hi; j++) {
            if (a[j] > pivot) {
                int t = a[i]; a[i] = a[j]; a[j] = t;
                i++;
            }
        }
        int t = a[i]; a[i] = a[hi]; a[hi] = t;
        if (i == target_idx) return a[i];
        if (i < target_idx) lo = i + 1;
        else hi = i - 1;
    }
    return a[lo];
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
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }
    printf("Enter k: ");
    if (scanf("%d", &k) != 1 || k < 1 || k > n) {
        printf("Invalid k.\n");
        return 1;
    }
    printf("%d\n", quickselect(a, 0, n - 1, k - 1));
    return 0;
}
