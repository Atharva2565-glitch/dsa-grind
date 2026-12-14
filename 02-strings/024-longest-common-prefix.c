/*
 * 024. Longest Common Prefix (Easy)
 * Input: n then n words. Print the longest common prefix string (print
 * nothing/empty line if none).
 *
 * Pattern: Compare character by character across all words
 * Sample Input:
 * 3
 * flower
 * flow
 * flight
 * Sample Output:
 * fl
 * Solved — compare every word against the first, column by column, O(n*m).
 */

#include <stdio.h>
#include <string.h>

#define MAXW 128
#define MAXLEN 256

int main(void) {
    static char words[MAXW][MAXLEN];
    int n, i, j;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAXW) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d words:\n", n);
    for (i = 0; i < n; i++) {
        if (scanf("%255s", words[i]) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
    }
    int len = (int)strlen(words[0]);
    for (j = 0; j < len; j++) {
        for (i = 1; i < n; i++) {
            if (words[i][j] != words[0][j]) {
                printf("%.*s\n", j, words[0]);
                return 0;
            }
        }
    }
    printf("%s\n", words[0]);
    return 0;
}
