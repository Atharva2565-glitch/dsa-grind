/*
 * 062. Add Two Numbers (Medium)
 * Input: n then n digits (list 1 reversed digits), m then m digits
 * (list 2). Print digits of the sum, reversed order.
 *
 * Pattern: Digit-by-digit carry traversal
 * Sample Input:
 * 3
 * 2 4 3
 * 3
 * 5 6 4
 * Sample Output:
 * 7 0 8
 * Solved — digit-by-digit traversal with carry (lists are reversed), O(max(n, m)).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;

static Node *new_node(int val) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) { printf("Out of memory.\n"); exit(1); }
    n->val = val;
    n->next = NULL;
    return n;
}

static void free_list(Node *h) {
    while (h) { Node *nx = h->next; free(h); h = nx; }
}

static Node *read_list(const char *label) {
    int n, i;
    printf("Enter %s count: ", label);
    if (scanf("%d", &n) != 1 || n < 0) { printf("Invalid size.\n"); exit(1); }
    printf("Enter %d digits: ", n);
    Node *head = NULL, **tail = &head;
    for (i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) { printf("\nInvalid input.\n"); exit(1); }
        *tail = new_node(x);
        tail = &(*tail)->next;
    }
    return head;
}

int main(void) {
    Node *a = read_list("first list");
    Node *b = read_list("second list");
    Node *a_head = a, *b_head = b;

    Node dummy, *tail = &dummy;
    int carry = 0;
    while (a || b || carry) {
        int sum = carry + (a ? a->val : 0) + (b ? b->val : 0);
        tail->next = new_node(sum % 10);
        tail = tail->next;
        carry = sum / 10;
        if (a) a = a->next;
        if (b) b = b->next;
    }

    int first = 1;
    for (Node *cur = dummy.next; cur; cur = cur->next) {
        printf("%s%d", first ? "" : " ", cur->val);
        first = 0;
    }
    printf("\n");
    free_list(dummy.next);
    free_list(a_head);
    free_list(b_head);
    return 0;
}
