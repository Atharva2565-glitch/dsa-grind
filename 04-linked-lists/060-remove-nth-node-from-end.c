/*
 * 060. Remove Nth Node From End of List (Medium)
 * Input: n then n values, then position from end to remove (1-based).
 * Print the list after removal.
 *
 * Pattern: Dummy node + fast pointer gap of n
 * Sample Input:
 * 5
 * 1 2 3 4 5
 * 2
 * Sample Output:
 * 1 2 3 5
 * Solved — dummy node + fast pointer kept n steps ahead, O(n).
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

int main(void) {
    int n, i, pos;
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d values: ", n);
    Node *head = NULL, **tail = &head;
    for (i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) { printf("\nInvalid input.\n"); return 1; }
        *tail = new_node(x);
        tail = &(*tail)->next;
    }
    printf("Enter position from end to remove (1-based): ");
    if (scanf("%d", &pos) != 1 || pos < 1 || pos > n) { printf("Invalid position.\n"); return 1; }

    Node dummy, *slow = &dummy, *fast = &dummy;
    dummy.next = head;
    for (i = 0; i < pos; i++) fast = fast->next;
    while (fast->next) {
        fast = fast->next;
        slow = slow->next;
    }
    Node *victim = slow->next;
    slow->next = victim->next;
    free(victim);

    int first = 1;
    for (Node *cur = dummy.next; cur; cur = cur->next) {
        printf("%s%d", first ? "" : " ", cur->val);
        first = 0;
    }
    printf("\n");
    while (dummy.next) { Node *nx = dummy.next->next; free(dummy.next); dummy.next = nx; }
    return 0;
}
