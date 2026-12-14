/*
 * 034. Group Anagrams (Medium)
 * Input: n then n lowercase words. Print anagram groups, one group per
 * line as space-separated words (group order may vary).
 *
 * Pattern: Sorted-letter (or count) key in a hash map
 * Sample Input:
 * 6
 * eat
 * tea
 * tan
 * ate
 * nat
 * bat
 * Sample Output:
 * eat tea ate
 * tan nat
 * bat
 * Solved — letter-count signature groups anagrams together, O(n * k).
 */

#include <stdio.h>
#include <string.h>

#define MAXW 256
#define MAXLEN 64

int main(void) {
    static char words[MAXW][MAXLEN];
    static int sig[MAXW][26];
    static int group_of[MAXW];
    int n, i, j, g, groups = 0;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAXW) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d lowercase words:\n", n);
    for (i = 0; i < n; i++) {
        if (scanf("%63s", words[i]) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        for (j = 0; words[i][j] != '\0'; j++) {
            if (words[i][j] >= 'a' && words[i][j] <= 'z') sig[i][words[i][j] - 'a']++;
        }
    }

    for (i = 0; i < n; i++) {
        int found = -1;
        for (g = 0; g < groups; g++) {
            int rep = 0;
            while (rep < n && group_of[rep] != g) rep++;
            if (memcmp(sig[i], sig[rep], sizeof(sig[i])) == 0) {
                found = g;
                break;
            }
        }
        if (found < 0) found = groups++;
        group_of[i] = found;
    }

    for (g = 0; g < groups; g++) {
        int first = 1;
        for (i = 0; i < n; i++) {
            if (group_of[i] == g) {
                printf("%s%s", first ? "" : " ", words[i]);
                first = 0;
            }
        }
        printf("\n");
    }
    return 0;
}
