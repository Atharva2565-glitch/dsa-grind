/*
 * 052. Search in Rotated Sorted Array (Medium)
 * Input: n, n distinct rotated-sorted values, target. Print index of
 * target or -1.
 *
 * Pattern: Modified binary search: one half is always sorted
 * Sample Input:
 * 7
 * 4 5 6 7 0 1 2
 * 0
 * Sample Output:
 * 4
 * Solved — modified binary search: one half is always sorted, O(log n).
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

    int lo = 0, hi = n - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) { ans = mid; break; }
        if (a[lo] <= a[mid]) {
            if (target >= a[lo] && target < a[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {
            if (target > a[mid] && target <= a[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}
