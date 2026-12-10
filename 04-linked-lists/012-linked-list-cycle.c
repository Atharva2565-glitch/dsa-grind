/*
 * 012. Linked List Cycle (Easy) — Floyd's tortoise and hare.
 * Detects whether a list loops back on itself. Time O(n), Space O(1).
 *
 * Input: n, n values, cycle position (1-based index the tail points
 * back to, or 0 for no cycle).
 * Sample: 3 2 0 -4, cycle at 2 -> Cycle detected: YES
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 256

typedef struct Node {
    int data;
    struct Node *next;
} Node;

int main(void) {
    int n, i, cyclePos;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }

    Node *head = NULL, *tail = NULL;
    Node **nodes = (Node **)malloc(sizeof(Node *) * n);
    if (nodes == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        int value;
        printf("Element %d: ", i + 1);
        if (scanf("%d", &value) != 1) {
            printf("Invalid input.\n");
            free(nodes);
            return 1;
        }
        Node *node = (Node *)malloc(sizeof(Node));
        if (node == NULL) {
            printf("Memory allocation failed.\n");
            free(nodes);
            return 1;
        }
        node->data = value;
        node->next = NULL;
        nodes[i] = node;
        if (head == NULL) head = tail = node;
        else { tail->next = node; tail = node; }
    }

    printf("Cycle position (0 = none, else 1-based index): ");
    if (scanf("%d", &cyclePos) != 1 || cyclePos < 0 || cyclePos > n) {
        printf("Invalid cycle position.\n");
        return 1;
    }
    if (cyclePos > 0) tail->next = nodes[cyclePos - 1];

    /* Floyd's algorithm */
    Node *slow = head, *fast = head;
    int hasCycle = 0;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) { hasCycle = 1; break; }
    }

    printf("Cycle detected: %s\n", hasCycle ? "YES" : "NO");

    /* Freeing is safe only via the nodes array when a cycle exists. */
    for (i = 0; i < n; i++) free(nodes[i]);
    free(nodes);
    return 0;
}
