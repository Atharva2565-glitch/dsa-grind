/*
 * 023. Valid Palindrome (Easy)
 * Input: one full line (may contain spaces and punctuation). Print YES
 * if it reads the same forwards and backwards ignoring case and non-
 * alphanumeric characters, else NO.
 *
 * Pattern: Two pointers from both ends, skip non-alphanumeric
 * Sample Input:
 * A man, a plan, a canal: Panama
 * Sample Output:
 * YES
 * Solved — two pointers from both ends, skipping non-alphanumerics, O(n).
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(void) {
    char s[4096];
    printf("Enter a sentence: ");
    if (!fgets(s, sizeof(s), stdin)) {
        printf("Invalid input.\n");
        return 1;
    }
    int lo = 0, hi = (int)strlen(s) - 1;
    while (lo < hi) {
        while (lo < hi && !isalnum((unsigned char)s[lo])) lo++;
        while (lo < hi && !isalnum((unsigned char)s[hi])) hi--;
        if (lo >= hi) break;
        if (tolower((unsigned char)s[lo]) != tolower((unsigned char)s[hi])) {
            printf("NO\n");
            return 0;
        }
        lo++;
        hi--;
    }
    printf("YES\n");
    return 0;
}
