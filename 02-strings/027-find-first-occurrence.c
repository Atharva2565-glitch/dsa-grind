/*
 * 027. Find the Index of the First Occurrence in a String (Easy)
 * Input: haystack on line 1, needle on line 2. Print index of needle
 * in haystack, or -1.
 *
 * Pattern: Naive search first, then KMP upgrade
 * Sample Input:
 * sadbutsad
 * sad
 * Sample Output:
 * 0
 * Solved — KMP prefix function (LPS), O(n + m) time.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void strip_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) s[--len] = '\0';
}

int main(void) {
    char hay[4096], needle[4096];
    printf("Enter haystack: ");
    if (!fgets(hay, sizeof(hay), stdin)) {
        printf("Invalid input.\n");
        return 1;
    }
    printf("Enter needle: ");
    if (!fgets(needle, sizeof(needle), stdin)) {
        printf("Invalid input.\n");
        return 1;
    }
    strip_newline(hay);
    strip_newline(needle);

    int n = (int)strlen(hay), m = (int)strlen(needle);
    if (m == 0) {
        printf("0\n");
        return 0;
    }
    int *lps = (int *)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
    if (!lps) {
        printf("Out of memory.\n");
        return 1;
    }
    for (int i = 0, len = 0; i < m; ) {
        if (needle[i] == needle[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
    int j = 0, answer = -1;
    for (int i = 0; i < n; ) {
        if (hay[i] == needle[j]) {
            i++;
            j++;
            if (j == m) {
                answer = i - j;
                break;
            }
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    free(lps);
    printf("%d\n", answer);
    return 0;
}
