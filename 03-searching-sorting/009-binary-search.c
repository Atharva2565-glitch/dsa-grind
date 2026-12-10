/*
 * 009. Binary Search (Easy) — O(log n) on a sorted array.
 * Returns the FIRST position of the target (1-based), or -1.
 *
 * Input: n, sorted elements, target.
 * Sample: 1 2 3 4 5, target 4 -> Position: 4
 */

#include <stdio.h>

#define MAX 256

int main(void) {
    int a[MAX], n, target, i;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("Element %d (ascending): ", i + 1);
        if (scanf("%d", &a[i]) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        if (i > 0 && a[i] < a[i - 1]) {
            printf("Array must be sorted in ascending order.\n");
            return 1;
        }
    }
    printf("Enter target: ");
    if (scanf("%d", &target) != 1) {
        printf("Invalid target.\n");
        return 1;
    }

    int low = 0, high = n - 1, found = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (a[mid] == target) {
            found = mid;
            high = mid - 1; /* keep searching left for the first occurrence */
        } else if (a[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (found >= 0) {
        printf("Position: %d\n", found + 1);
    } else {
        printf("Position: -1 (not found)\n");
    }
    return 0;
}
