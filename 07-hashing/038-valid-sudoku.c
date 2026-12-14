/*
 * 038. Valid Sudoku (Medium)
 * Input: 9 lines of 9 characters (digits and '.'). Print YES if the
 * board is valid so far (no duplicate in any row/column/box), else NO.
 *
 * Pattern: Hash sets per row, column and 3x3 box
 * Sample Input:
 * 53..7....
 * 6..195...
 * .98....6.
 * 8...6...3
 * 4..8.3..1
 * 7...2...6
 * .6....28.
 * ...419..5
 * ....8..79
 * Sample Output:
 * YES
 * Solved — seen-digit flags per row, column and 3x3 box, O(81).
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    char board[9][16];
    static int row_seen[9][10], col_seen[9][10], box_seen[9][10];

    printf("Enter 9 lines of 9 characters (digits and '.'):\n");
    for (int i = 0; i < 9; i++) {
        if (!fgets(board[i], sizeof(board[i]), stdin)) {
            printf("Invalid input.\n");
            return 1;
        }
        if (strlen(board[i]) < 9 && !feof(stdin)) {
            /* short/padded lines still parsed below by character check */
        }
    }
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            char ch = board[i][j];
            if (ch == '.') continue;
            if (ch < '1' || ch > '9') {
                printf("NO\n");
                return 0;
            }
            int d = ch - '0';
            int b = (i / 3) * 3 + j / 3;
            if (row_seen[i][d] || col_seen[j][d] || box_seen[b][d]) {
                printf("NO\n");
                return 0;
            }
            row_seen[i][d] = col_seen[j][d] = box_seen[b][d] = 1;
        }
    }
    printf("YES\n");
    return 0;
}
