/*
 * 049. Merge Sorted Array (Easy)
 * Input: n1 then n1 sorted values, n2 then n2 sorted values. Print the
 * merged sorted array.
 *
 * Pattern: Merge two sorted arrays with two/three pointers
 * Sample Input:
 * 3
 * 1 3 5
 * 3
 * 2 4 6
 * Sample Output:
 * 1 2 3 4 5 6
 * Solved — merge two sorted arrays with i/j pointers, O(n1 + n2).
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

    int x = 0, y = 0, k = 0;
    while (x < n1 && y < n2) out[k++] = (a[x] <= b[y]) ? a[x++] : b[y++];
    while (x < n1) out[k++] = a[x++];
    while (y < n2) out[k++] = b[y++];
    for (i = 0; i < k; i++) printf("%s%d", i ? " " : "", out[i]);
    printf("\n");
    return 0;
}
