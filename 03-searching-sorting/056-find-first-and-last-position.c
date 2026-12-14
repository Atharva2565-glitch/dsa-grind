/*
 * 056. Find First and Last Position of Element in Sorted Array (Medium)
 * Input: n, n sorted integers, target. Print first and last 0-based
 * positions, or -1 -1.
 *
 * Pattern: Two binary searches (lower and upper bound)
 * Sample Input:
 * 6
 * 5 7 7 8 8 10
 * 8
 * Sample Output:
 * 3 4
 * Solved — two binary searches (lower & upper bound), O(log n).
 */

#include <stdio.h>

#define MAX 512

static int bound_left(const int *a, int n, int target) {
    int lo = 0, hi = n - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) { ans = mid; hi = mid - 1; }
        else if (a[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return ans;
}

static int bound_right(const int *a, int n, int target) {
    int lo = 0, hi = n - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) { ans = mid; lo = mid + 1; }
        else if (a[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return ans;
}

int main(void) {
    int a[MAX], n, target, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }
    printf("Enter target: ");
    if (scanf("%d", &target) != 1) { printf("Invalid target.\n"); return 1; }

    int first = bound_left(a, n, target);
    if (first < 0) {
        printf("-1 -1\n");
        return 0;
    }
    printf("%d %d\n", first, bound_right(a, n, target));
    return 0;
}
