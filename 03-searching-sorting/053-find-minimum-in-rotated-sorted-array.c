/*
 * 053. Find Minimum in Rotated Sorted Array (Medium)
 * Input: n then n distinct rotated-sorted values. Print the minimum.
 *
 * Pattern: Binary search against the last element
 * Sample Input:
 * 5
 * 3 4 5 1 2
 * Sample Output:
 * 1
 * Solved — binary search against the last element, O(log n).
 */

#include <stdio.h>

#define MAX 512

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

    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1;
        else hi = mid;
    }
    printf("%d\n", a[lo]);
    return 0;
}
