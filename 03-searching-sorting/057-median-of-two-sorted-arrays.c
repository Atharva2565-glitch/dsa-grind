/*
 * 057. Median of Two Sorted Arrays (Hard)
 * Input: n1 then values, n2 then values (both sorted). Print the
 * median of the combined array.
 *
 * Pattern: Two-pointer merge (then binary partition upgrade)
 * Sample Input:
 * 2
 * 1 3
 * 1
 * 2
 * Sample Output:
 * 2
 * Solved — merge the two sorted arrays, then read the middle, O(n1 + n2).
 * (Starter version; the O(log) partition upgrade is the hard-mode follow-up.)
 */

#include <stdio.h>

#define MAX 512

int main(void) {
    static int a[MAX], b[MAX], out[2 * MAX];
    int n1, n2, i;

    printf("Enter n1: ");
    if (scanf("%d", &n1) != 1 || n1 < 0 || n1 > MAX) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d integers: ", n1);
    for (i = 0; i < n1; i++) if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    printf("Enter n2: ");
    if (scanf("%d", &n2) != 1 || n2 < 0 || n2 > MAX) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d integers: ", n2);
    for (i = 0; i < n2; i++) if (scanf("%d", &b[i]) != 1) { printf("\nInvalid input.\n"); return 1; }

    int total = n1 + n2;
    if (total == 0) {
        printf("0\n");
        return 0;
    }
    int x = 0, y = 0, k = 0;
    while (x < n1 && y < n2) out[k++] = (a[x] <= b[y]) ? a[x++] : b[y++];
    while (x < n1) out[k++] = a[x++];
    while (y < n2) out[k++] = b[y++];

    if (total % 2 == 1) {
        printf("%d\n", out[total / 2]);
    } else {
        long long sum = (long long)out[total / 2 - 1] + out[total / 2];
        if (sum % 2 == 0) printf("%lld\n", sum / 2);
        else printf("%.1f\n", sum / 2.0);
    }
    return 0;
}
