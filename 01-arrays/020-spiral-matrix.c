/*
 * 020. Spiral Matrix (Medium)
 * Input: rows, cols, then the matrix. Print all elements in spiral
 * order.
 *
 * Pattern: Peel layers / maintain four bounds
 * Sample Input:
 * 3
 * 3
 * 1 2 3
 * 4 5 6
 * 7 8 9
 * Sample Output:
 * 1 2 3 6 9 8 7 4 5
 * Solved — four moving bounds peeling one layer at a time, O(r*c).
 */

#include <stdio.h>

#define MAX 128

int main(void) {
    int a[MAX][MAX], r, c, i, j;
    int top, bottom, left, right, first = 1;

    printf("Enter rows: ");
    if (scanf("%d", &r) != 1 || r <= 0 || r > MAX) {
        printf("Invalid rows.\n");
        return 1;
    }
    printf("Enter cols: ");
    if (scanf("%d", &c) != 1 || c <= 0 || c > MAX) {
        printf("Invalid cols.\n");
        return 1;
    }
    printf("Enter the matrix (%d x %d):\n", r, c);
    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            if (scanf("%d", &a[i][j]) != 1) {
                printf("Invalid input.\n");
                return 1;
            }
        }
    }

    top = 0; bottom = r - 1; left = 0; right = c - 1;
    while (top <= bottom && left <= right) {
        for (j = left; j <= right; j++) { printf("%s%d", first ? "" : " ", a[top][j]); first = 0; }
        top++;
        for (i = top; i <= bottom; i++) { printf("%s%d", first ? "" : " ", a[i][right]); first = 0; }
        right--;
        if (top <= bottom) {
            for (j = right; j >= left; j--) { printf("%s%d", first ? "" : " ", a[bottom][j]); first = 0; }
            bottom--;
        }
        if (left <= right) {
            for (i = bottom; i >= top; i--) { printf("%s%d", first ? "" : " ", a[i][left]); first = 0; }
            left++;
        }
    }
    printf("\n");
    return 0;
}
