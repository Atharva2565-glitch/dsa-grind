/*
 * 013. Fibonacci Number (Easy) — iterative DP, O(n) time / O(1) space.
 * Prints F(0)..F(n) and the value of F(n). F(0)=0, F(1)=1.
 *
 * Sample: n=10 -> Series: 0 1 1 2 3 5 8 13 21 34 55 | F(10) = 55
 */

#include <stdio.h>

int main(void) {
    int n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 90) {
        printf("Invalid n (use 0 to 90).\n");
        return 1;
    }

    long long a = 0, b = 1, fib = 0;
    printf("Series:");
    for (i = 0; i <= n; i++) {
        printf(" %lld", a);
        fib = a;
        long long next = a + b;
        a = b;
        b = next;
    }
    printf("\nF(%d) = %lld\n", n, fib);
    return 0;
}
