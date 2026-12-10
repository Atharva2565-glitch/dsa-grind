/*
 * 010. Search Insert Position (Easy) — lower_bound on a sorted array.
 * Returns the position (1-based) where the target should be inserted
 * to keep the array sorted, or its existing position if present.
 *
 * Sample: 1 3 5 6, target 5 -> Position: 3 | target 2 -> Position: 2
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

    int low = 0, high = n;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (a[mid] < target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }

    printf("Position: %d\n", low + 1);
    return 0;
}
