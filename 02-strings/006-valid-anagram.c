/*
 * 006. Valid Anagram (Easy) — same letters, same counts, any order.
 * Frequency-count both words (256 ASCII slots). O(n).
 *
 * Sample: listen / silent -> Valid Anagram: YES
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    char s[256], t[256];
    int freq[256] = {0};
    int i;

    printf("Enter first word: ");
    if (scanf("%255s", s) != 1) {
        printf("Invalid input.\n");
        return 1;
    }
    printf("Enter second word: ");
    if (scanf("%255s", t) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    if (strlen(s) != strlen(t)) {
        printf("Valid Anagram: NO\n");
        return 0;
    }
    for (i = 0; s[i] != '\0'; i++) freq[(unsigned char)s[i]]++;
    for (i = 0; t[i] != '\0'; i++) freq[(unsigned char)t[i]]--;

    for (i = 0; i < 256; i++) {
        if (freq[i] != 0) {
            printf("Valid Anagram: NO\n");
            return 0;
        }
    }
    printf("Valid Anagram: YES\n");
    return 0;
}
