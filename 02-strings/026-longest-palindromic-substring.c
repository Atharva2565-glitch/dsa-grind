/*
 * 026. Longest Palindromic Substring (Medium)
 * Input: one word. Print its longest palindromic substring (if tie,
 * any one is fine, e.g. bab or aba).
 *
 * Pattern: Expand around centers
 * Sample Input:
 * babad
 * Sample Output:
 * bab
 * Solved — expand around every center (odd & even), O(n^2).
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    char s[4096];
    printf("Enter a word: ");
    if (scanf("%4095s", s) != 1) {
        printf("Invalid input.\n");
        return 1;
    }
    int n = (int)strlen(s);
    int best_start = 0, best_len = (n > 0) ? 1 : 0;
    for (int c = 0; c < n; c++) {
        for (int parity = 0; parity <= 1; parity++) {
            int lo = c, hi = c + parity;
            while (lo >= 0 && hi < n && s[lo] == s[hi]) {
                if (hi - lo + 1 > best_len) {
                    best_len = hi - lo + 1;
                    best_start = lo;
                }
                lo--;
                hi++;
            }
        }
    }
    printf("%.*s\n", best_len, s + best_start);
    return 0;
}
