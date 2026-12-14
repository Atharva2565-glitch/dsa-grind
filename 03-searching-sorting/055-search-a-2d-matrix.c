/*
 * 055. Search a 2D Matrix (Medium)
 * Input: rows, cols, matrix, target. Each row sorted and each row's
 * first element > previous row's last. Print YES/NO.
 *
 * Pattern: Binary search treating the matrix as 1D
 * Sample Input:
 * 2
 * 4
 * 1 3 5 7
 * 10 11 16 20
 * 3
 * Sample Output:
 * YES
 * Solved — treat the matrix as one sorted 1D array, binary search it, O(log(m*n)).
 */

#include <stdio.h>

#define MAX 128

int main(void) {
    static int a[MAX][MAX];
    int rows, cols, i, j, target;

    printf("Enter rows: ");
    if (scanf("%d", &rows) != 1 || rows <= 0 || rows > MAX) { printf("Invalid rows.\n"); return 1; }
    printf("Enter cols: ");
    if (scanf("%d", &cols) != 1 || cols <= 0 || cols > MAX) { printf("Invalid cols.\n"); return 1; }
    printf("Enter the matrix (%d x %d):\n", rows, cols);
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (scanf("%d", &a[i][j]) != 1) { printf("Invalid input.\n"); return 1; }
        }
    }
    printf("Enter target: ");
    if (scanf("%d", &target) != 1) { printf("Invalid target.\n"); return 1; }

    int lo = 0, hi = rows * cols - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int v = a[mid / cols][mid % cols];
        if (v == target) {
            printf("YES\n");
            return 0;
        } else if (v < target) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    printf("NO\n");
    return 0;
}
