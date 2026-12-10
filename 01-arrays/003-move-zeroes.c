/*
 * 003. Move Zeroes (Easy).
 * Move all zeroes to the end, keeping the order of non-zero elements.
 * Two pointers, O(n) time, O(1) extra space.
 *
 * Sample: 0 1 0 3 12 -> 1 3 12 0 0
 */

#include <stdio.h>

#define MAX 256

int main(void) {
    int a[MAX], n, i, writePos = 0;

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

    for (i = 0; i < n; i++) {
        if (a[i] != 0) a[writePos++] = a[i];
    }
    while (writePos < n) a[writePos++] = 0;

    printf("Array: ");
    for (i = 0; i < n; i++) printf("%d%s", a[i], i + 1 < n ? " " : "\n");
    return 0;
}
