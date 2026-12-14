/*
 * 061. Palindrome Linked List (Easy)
 * Input: n then n values. Print YES if the list values form a
 * palindrome, else NO.
 *
 * Pattern: Find middle, reverse second half, compare
 * Sample Input:
 * 4
 * 1 2 2 1
 * Sample Output:
 * YES
 * Solved — find middle, reverse second half, compare both halves, O(n).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;

static Node *reverse_list(Node *h) {
    Node *prev = NULL;
    while (h) {
        Node *nx = h->next;
        h->next = prev;
        prev = h;
        h = nx;
    }
    return prev;
}

int main(void) {
    int n, i;
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d values: ", n);
    Node *head = NULL, **tail = &head;
    for (i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) { printf("\nInvalid input.\n"); return 1; }
        Node *node = (Node *)malloc(sizeof(Node));
        if (!node) { printf("Out of memory.\n"); return 1; }
        node->val = x;
        node->next = NULL;
        *tail = node;
        tail = &node->next;
    }

    Node *slow = head, *fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node *second = reverse_list(slow->next);

    int ok = 1;
    Node *p1 = head, *p2 = second;
    while (p2) {
        if (p1->val != p2->val) ok = 0;
        p1 = p1->next;
        p2 = p2->next;
    }
    printf("%s\n", ok ? "YES" : "NO");

    slow->next = reverse_list(second);
    while (head) { Node *nx = head->next; free(head); head = nx; }
    return 0;
}
