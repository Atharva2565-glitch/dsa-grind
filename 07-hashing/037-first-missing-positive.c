/*
 * 037. First Missing Positive (Hard)
 * Input: n then n integers. Print the smallest missing positive
 * integer in O(n) time, O(1) extra space.
 *
 * Pattern: In-place placement: put x at index x-1
 * Sample Input:
 * 4
 * 3 4 -1 1
 * Sample Output:
 * 2
 * Solved — in-place placement: value x belongs at index x-1, O(n).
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
        if (scanf("%d", &a[i]) != 1) {
            printf("\nInvalid input.\n");
            return 1;
        }
    }

    for (i = 0; i < n; i++) {
        while (a[i] >= 1 && a[i] <= n && a[a[i] - 1] != a[i]) {
            int target = a[i] - 1;
            int t = a[i];
            a[i] = a[target];
            a[target] = t;
        }
    }
    for (i = 0; i < n; i++) {
        if (a[i] != i + 1) {
            printf("%d\n", i + 1);
            return 0;
        }
    }
    printf("%d\n", n + 1);
    return 0;
}
