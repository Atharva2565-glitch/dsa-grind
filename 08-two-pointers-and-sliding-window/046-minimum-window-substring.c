/*
 * 046. Minimum Window Substring (Hard)
 * Input: s on line 1, t on line 2. Print the smallest substring of s
 * containing every character of t (print empty line if none).
 *
 * Pattern: Sliding window with needed/have frequency counts
 * Sample Input:
 * ADOBECODEBANC
 * ABC
 * Sample Output:
 * BANC
 * Solved — sliding window with needed/have counts, O(|s| + |t|).
 */

#include <stdio.h>
#include <string.h>
#include <limits.h>

static void strip_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) s[--len] = '\0';
}

int main(void) {
    char s[4096], t[4096];
    int need[256] = {0}, have[256] = {0};

    printf("Enter s: ");
    if (!fgets(s, sizeof(s), stdin)) { printf("Invalid input.\n"); return 1; }
    printf("Enter t: ");
    if (!fgets(t, sizeof(t), stdin)) { printf("Invalid input.\n"); return 1; }
    strip_newline(s);
    strip_newline(t);

    int required = 0;
    for (int i = 0; t[i] != '\0'; i++) {
        unsigned char c = (unsigned char)t[i];
        if (need[c] == 0) required++;
        need[c]++;
    }
    if (required == 0) {
        printf("\n");
        return 0;
    }

    int formed = 0, lo = 0, best_len = INT_MAX, best_lo = 0;
    int slen = (int)strlen(s);
    for (int r = 0; r < slen; r++) {
        unsigned char c = (unsigned char)s[r];
        have[c]++;
        if (need[c] > 0 && have[c] == need[c]) formed++;
        while (formed == required) {
            int len = r - lo + 1;
            if (len < best_len) {
                best_len = len;
                best_lo = lo;
            }
            unsigned char cl = (unsigned char)s[lo];
            if (need[cl] > 0 && have[cl] == need[cl]) formed--;
            have[cl]--;
            lo++;
        }
    }
    if (best_len == INT_MAX) printf("\n");
    else printf("%.*s\n", best_len, s + best_lo);
    return 0;
}
