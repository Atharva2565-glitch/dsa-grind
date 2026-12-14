/*
 * 019. Set Matrix Zeroes (Medium)
 * Input: rows, cols, then the matrix. If a cell is 0, set its whole
 * row and column to 0. Print the matrix.
 *
 * Pattern: Marker row/column flags, O(1) extra trick
 * Sample Input:
 * 3
 * 3
 * 1 1 1
 * 1 0 1
 * 1 1 1
 * Sample Output:
 * 1 0 1
 * 0 0 0
 * 1 0 1
 * Solved — first row/column as marker flags, O(1) extra space.
 */

#include <stdio.h>

#define MAX 128

int main(void) {
    int a[MAX][MAX], r, c, i, j;
    int first_row_zero = 0, first_col_zero = 0;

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

    for (j = 0; j < c; j++) if (a[0][j] == 0) first_row_zero = 1;
    for (i = 0; i < r; i++) if (a[i][0] == 0) first_col_zero = 1;

    for (i = 1; i < r; i++) {
        for (j = 1; j < c; j++) {
            if (a[i][j] == 0) {
                a[i][0] = 0;
                a[0][j] = 0;
            }
        }
    }
    for (i = 1; i < r; i++) {
        for (j = 1; j < c; j++) {
            if (a[i][0] == 0 || a[0][j] == 0) a[i][j] = 0;
        }
    }
    if (first_row_zero) for (j = 0; j < c; j++) a[0][j] = 0;
    if (first_col_zero) for (i = 0; i < r; i++) a[i][0] = 0;

    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) printf("%s%d", j ? " " : "", a[i][j]);
        printf("\n");
    }
    return 0;
}
