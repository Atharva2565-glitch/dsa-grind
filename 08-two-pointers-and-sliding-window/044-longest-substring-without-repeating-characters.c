/*
 * 044. Longest Substring Without Repeating Characters (Medium)
 * Input: one word (no spaces). Print the length of the longest
 * substring without repeating characters.
 *
 * Pattern: Sliding window with last-seen index
 * Sample Input:
 * abcabcbb
 * Sample Output:
 * 3
 * Solved — sliding window with last-seen index per character, O(n).
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    char s[4096];
    int last[256];

    printf("Enter a word: ");
    if (scanf("%4095s", s) != 1) {
        printf("Invalid input.\n");
        return 1;
    }
    for (int i = 0; i < 256; i++) last[i] = -1;

    int left = 0, best = 0;
    int n = (int)strlen(s);
    for (int i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (last[c] >= left) left = last[c] + 1;
        last[c] = i;
        int len = i - left + 1;
        if (len > best) best = len;
    }
    printf("%d\n", best);
    return 0;
}
