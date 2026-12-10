/*
 * 001. Two Sum (Easy)
 * Given an array and a target, find two distinct indices whose values
 * add up to the target. Prints 1-based positions, or "No solution".
 * Brute force O(n^2) — the version every interviewer expects you to
 * improve to O(n) with a hash map afterwards.
 *
 * Sample: n=5, 1 2 3 4 5, target 9 -> Indices: 4 5
 */

#include <stdio.h>

#define MAX 256

int main(void) {
    int a[MAX], n, target, i, j;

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
    printf("Enter target: ");
    if (scanf("%d", &target) != 1) {
        printf("Invalid target.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (a[i] + a[j] == target) {
                printf("Indices: %d %d\n", i + 1, j + 1);
                return 0;
            }
        }
    }
    printf("No solution\n");
    return 0;
}
