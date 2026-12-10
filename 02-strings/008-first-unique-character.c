/*
 * 008. First Unique Character in a String (Easy).
 * First character whose total frequency is exactly 1.
 * Prints its 1-based position, or 0 when there is none.
 *
 * Sample: leetcode -> 1   |   aabb -> 0
 */

#include <stdio.h>

int main(void) {
    char s[256];
    int freq[256] = {0};
    int i;

    printf("Enter a word: ");
    if (scanf("%255s", s) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    for (i = 0; s[i] != '\0'; i++) freq[(unsigned char)s[i]]++;

    int position = 0;
    for (i = 0; s[i] != '\0'; i++) {
        if (freq[(unsigned char)s[i]] == 1) {
            position = i + 1;
            break;
        }
    }

    printf("First unique character position: %d\n", position);
    return 0;
}
