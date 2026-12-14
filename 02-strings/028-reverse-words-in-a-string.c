/*
 * 028. Reverse Words in a String (Medium)
 * Input: one full sentence line (leading/trailing/multiple spaces
 * allowed). Print words in reverse order, single-spaced.
 *
 * Pattern: Tokenize words, reverse their order
 * Sample Input:
 *   the sky   is blue  
 * Sample Output:
 * blue is sky the
 * Solved — scan words from the end, O(n).
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    char s[8192];
    printf("Enter a sentence: ");
    if (!fgets(s, sizeof(s), stdin)) {
        printf("Invalid input.\n");
        return 1;
    }
    int end = (int)strlen(s);
    while (end > 0 && (s[end - 1] == '\n' || s[end - 1] == '\r')) end--;

    int i = end - 1, first = 1;
    while (i >= 0) {
        while (i >= 0 && s[i] == ' ') i--;
        if (i < 0) break;
        int word_end = i;
        while (i >= 0 && s[i] != ' ') i--;
        int word_start = i + 1;
        printf("%s%.*s", first ? "" : " ", word_end - word_start + 1, s + word_start);
        first = 0;
    }
    printf("\n");
    return 0;
}
