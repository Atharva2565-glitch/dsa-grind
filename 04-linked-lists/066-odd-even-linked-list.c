/*
 * 066. Odd Even Linked List (Medium)
 * Input: n then n values. Group odd-position nodes together, then
 * even-position nodes, preserving order. Print the list.
 *
 * Pattern: Odd/even pointers, splice evens after odds
 * Sample Input:
 * 5
 * 1 2 3 4 5
 * Sample Output:
 * 1 3 5 2 4
 * Solved — odd/even pointers splice all even-position nodes after the odds, O(n).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;

int main(void) {
    int n, i;
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d values: ", n);

    Node dummy, *tail = &dummy;
    dummy.next = NULL;
    for (i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) { printf("\nInvalid input.\n"); return 1; }
        Node *node = (Node *)malloc(sizeof(Node));
        if (!node) { printf("Out of memory.\n"); return 1; }
        node->val = x;
        node->next = NULL;
        tail->next = node;
        tail = node;
    }

    Node *head = dummy.next;
    if (head && head->next) {
        Node *odd = head, *even = head->next, *even_head = even;
        while (even && even->next) {
            odd->next = even->next;
            odd = odd->next;
            even->next = odd->next;
            even = even->next;
        }
        odd->next = even_head;
    }

    int first = 1;
    Node *cur = head;
    while (cur) {
        Node *nx = cur->next;
        printf("%s%d", first ? "" : " ", cur->val);
        first = 0;
        free(cur);
        cur = nx;
    }
    printf("\n");
    return 0;
}
