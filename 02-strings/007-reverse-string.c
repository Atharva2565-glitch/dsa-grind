/*
 * 007. Reverse String (Easy) — in-place, two pointers from both ends.
 *
 * Input: one word.  Sample: hello -> olleh
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    char s[256];
    int len, i, j;

    printf("Enter a word: ");
    if (scanf("%255s", s) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    len = (int)strlen(s);
    for (i = 0, j = len - 1; i < j; i++, j--) {
        char tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
    }

    printf("Reversed: %s\n", s);
    return 0;
}
