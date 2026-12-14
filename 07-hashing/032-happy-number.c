/*
 * 032. Happy Number (Easy)
 * Input: one positive integer. Repeatedly replace it by the sum of
 * squares of its digits. Print YES if it reaches 1, else NO.
 *
 * Pattern: Detect cycle with a hash set (or Floyd)
 * Sample Input:
 * 19
 * Sample Output:
 * YES
 * Solved — Floyd cycle detection on the digit-square sequence, O(log n).
 */

#include <stdio.h>

static int squared_sum(int n) {
    int sum = 0;
    while (n > 0) {
        int d = n % 10;
        sum += d * d;
        n /= 10;
    }
    return sum;
}

int main(void) {
    long long input;

    printf("Enter a positive integer: ");
    if (scanf("%lld", &input) != 1 || input <= 0 || input > 2147483647LL) {
        printf("Invalid input.\n");
        return 1;
    }
    int slow = (int)input, fast = (int)input;
    do {
        slow = squared_sum(slow);
        fast = squared_sum(squared_sum(fast));
    } while (slow != fast);
    printf("%s\n", slow == 1 ? "YES" : "NO");
    return 0;
}
