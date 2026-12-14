/*
 * 050. Sort Colors (Medium)
 * Input: n then n values each 0, 1 or 2 (red/white/blue). Sort in
 * place and print.
 *
 * Pattern: Dutch national flag: three pointers
 * Sample Input:
 * 6
 * 2 0 2 1 1 0
 * Sample Output:
 * 0 0 1 1 2 2
 * Solved — Dutch national flag: three pointers, one pass, O(n).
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
    printf("Enter %d values (0, 1 or 2): ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1 || a[i] < 0 || a[i] > 2) {
            printf("\nInvalid input.\n");
            return 1;
        }
    }

    int lo = 0, mid = 0, hi = n - 1;
    while (mid <= hi) {
        if (a[mid] == 0) {
            int t = a[lo]; a[lo] = a[mid]; a[mid] = t;
            lo++;
            mid++;
        } else if (a[mid] == 2) {
            int t = a[hi]; a[hi] = a[mid]; a[mid] = t;
            hi--;
        } else {
            mid++;
        }
    }
    for (i = 0; i < n; i++) printf("%s%d", i ? " " : "", a[i]);
    printf("\n");
    return 0;
}
