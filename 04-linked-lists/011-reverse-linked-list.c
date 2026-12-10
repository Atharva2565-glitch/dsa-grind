/*
 * 011. Reverse Linked List (Easy)
 * Reverses a singly linked list in place (three-pointer method).
 * Time O(n), Space O(1).
 *
 * Input: n, then n values. Sample: 1 2 3 4 5 -> 5 4 3 2 1
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 256

typedef struct Node {
    int data;
    struct Node *next;
} Node;

static Node *reverseList(Node *head) {
    Node *prev = NULL;
    Node *curr = head;
    while (curr != NULL) {
        Node *next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

int main(void) {
    int n, i;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }

    Node *head = NULL, *tail = NULL;
    for (i = 0; i < n; i++) {
        int value;
        printf("Element %d: ", i + 1);
        if (scanf("%d", &value) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        Node *node = (Node *)malloc(sizeof(Node));
        if (node == NULL) {
            printf("Memory allocation failed.\n");
            return 1;
        }
        node->data = value;
        node->next = NULL;
        if (head == NULL) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    head = reverseList(head);

    printf("Reversed list: ");
    Node *cur = head;
    while (cur != NULL) {
        printf("%d%s", cur->data, cur->next != NULL ? " -> " : "\n");
        Node *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    return 0;
}
