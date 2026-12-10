/*
 * 002. Maximum Subarray (Medium) — Kadane's algorithm.
 * Largest sum of any contiguous subarray, in O(n). Handles the
 * all-negative case by starting from the first element.
 *
 * Sample: -2 -3 4 -1 -2 1 5 -3 -> Maximum subarray sum: 7
 */

#include <stdio.h>

#define MAX 256

int main(void) {
    int a[MAX], n, i;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("Element %d: ", i + 1);
        if (scanf("%d", &a[i]) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
    }

    int best = a[0], current = a[0];
    for (i = 1; i < n; i++) {
        current = (a[i] > current + a[i]) ? a[i] : current + a[i];
        if (current > best) best = current;
    }

    printf("Maximum subarray sum: %d\n", best);
    return 0;
}
