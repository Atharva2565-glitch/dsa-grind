/*
 * 004. Majority Element (Easy) — Boyer–Moore majority vote.
 * Finds an element occurring more than n/2 times, or reports none.
 * Pass 1 picks a candidate by cancelling pairs; pass 2 verifies it.
 *
 * Sample: 2 2 1 1 1 2 2 -> Majority element: 2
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

    int candidate = a[0], count = 1;
    for (i = 1; i < n; i++) {
        if (count == 0) {
            candidate = a[i];
            count = 1;
        } else if (a[i] == candidate) {
            count++;
        } else {
            count--;
        }
    }

    int occurrences = 0;
    for (i = 0; i < n; i++) {
        if (a[i] == candidate) occurrences++;
    }

    if (occurrences > n / 2) {
        printf("Majority element: %d\n", candidate);
    } else {
        printf("No majority element\n");
    }
    return 0;
}
