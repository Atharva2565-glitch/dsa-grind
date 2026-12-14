/*
 * 047. Remove Duplicates from Sorted Array (Easy)
 * Input: n then n sorted integers. Print the count of unique values on
 * line 1, then the unique prefix on line 2.
 *
 * Pattern: Write-index two pointers in place
 * Sample Input:
 * 5
 * 1 1 2 2 3
 * Sample Output:
 * 3
 * 1 2 3
 * Solved — write-index two pointers in place, O(n).
 */

#include <stdio.h>

#define MAX 512

int main(void) {
    int a[MAX], n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }

    int write = 0;
    for (i = 0; i < n; i++) {
        if (write == 0 || a[i] != a[write - 1]) {
            a[write++] = a[i];
        }
    }
    printf("%d\n", write);
    for (i = 0; i < write; i++) printf("%s%d", i ? " " : "", a[i]);
    printf("\n");
    return 0;
}
