/*
 * 022. Pascal's Triangle (Easy)
 * Input: numRows (>=1). Print the first numRows rows of Pascal's
 * triangle, one row per line.
 *
 * Pattern: Build each row from the row above
 * Sample Input:
 * 5
 * Sample Output:
 * 1
 * 1 1
 * 1 2 1
 * 1 3 3 1
 * 1 4 6 4 1
 * Solved — build each row from the row above, O(n^2).
 */

#include <stdio.h>

#define MAXROWS 30

int main(void) {
    long long prev[MAXROWS], cur[MAXROWS];
    int num_rows, r, j;

    printf("Enter number of rows: ");
    if (scanf("%d", &num_rows) != 1 || num_rows < 1 || num_rows > MAXROWS) {
        printf("Invalid rows (1 to %d).\n", MAXROWS);
        return 1;
    }
    for (r = 0; r < num_rows; r++) {
        cur[0] = cur[r] = 1;
        for (j = 1; j < r; j++) cur[j] = prev[j - 1] + prev[j];
        for (j = 0; j <= r; j++) printf("%s%lld", j ? " " : "", cur[j]);
        printf("\n");
        for (j = 0; j <= r; j++) prev[j] = cur[j];
    }
    return 0;
}
