/*
 * 040. 3Sum (Medium)
 * Input: n then n integers. Print every unique triplet that sums to 0,
 * one triplet per line as space-separated values.
 *
 * Pattern: Sort + two pointers, skip duplicates
 * Sample Input:
 * 6
 * -1 0 1 2 -1 -4
 * Sample Output:
 * -1 -1 2
 * -1 0 1
 * Solved — sort, fix one index, two-sum pointers; duplicates skipped, O(n^2).
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 512

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

int main(void) {
    int a[MAX], n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }
    qsort(a, (size_t)n, sizeof(int), cmp_int);

    for (i = 0; i + 2 < n; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        int lo = i + 1, hi = n - 1;
        while (lo < hi) {
            int sum = a[i] + a[lo] + a[hi];
            if (sum == 0) {
                printf("%d %d %d\n", a[i], a[lo], a[hi]);
                int lv = a[lo], hv = a[hi];
                while (lo < hi && a[lo] == lv) lo++;
                while (lo < hi && a[hi] == hv) hi--;
            } else if (sum < 0) {
                lo++;
            } else {
                hi--;
            }
        }
    }
    return 0;
}
