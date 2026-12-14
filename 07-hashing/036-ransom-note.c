/*
 * 036. Ransom Note (Easy)
 * Input: note word on line 1, magazine word on line 2. Print YES if
 * the note can be built from magazine letters (each letter used once),
 * else NO.
 *
 * Pattern: Frequency counts of magazine letters
 * Sample Input:
 * aa
 * bca
 * Sample Output:
 * NO
 * Solved — frequency counts of magazine letters, O(n + m).
 */

#include <stdio.h>

int main(void) {
    char note[4096], mag[4096];
    int count[26] = {0};
    int i;

    printf("Enter the note word: ");
    if (scanf("%4095s", note) != 1) {
        printf("Invalid input.\n");
        return 1;
    }
    printf("Enter the magazine word: ");
    if (scanf("%4095s", mag) != 1) {
        printf("Invalid input.\n");
        return 1;
    }
    for (i = 0; mag[i] != '\0'; i++) {
        if (mag[i] >= 'a' && mag[i] <= 'z') count[mag[i] - 'a']++;
    }
    for (i = 0; note[i] != '\0'; i++) {
        if (note[i] < 'a' || note[i] > 'z' || count[note[i] - 'a'] == 0) {
            printf("NO\n");
            return 0;
        }
        count[note[i] - 'a']--;
    }
    printf("YES\n");
    return 0;
}
