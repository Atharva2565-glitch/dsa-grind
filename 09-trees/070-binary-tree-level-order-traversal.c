/*
 * 070. Binary Tree Level Order Traversal (Medium)
 * Input: level-order tokens (null = missing). Print each level on its
 * own line.
 *
 * Pattern: BFS queue, process one level at a time
 * Sample Input:
 * 3 9 20 null null 15 7
 * Sample Output:
 * 3
 * 9 20
 * 15 7
 * Solved — BFS queue, snapshot the level size each round, O(n).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node { int val; struct Node *left, *right; } Node;

static Node *new_node(int val) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) { printf("Out of memory.\n"); exit(1); }
    n->val = val;
    n->left = n->right = NULL;
    return n;
}

static void free_tree(Node *r) {
    if (!r) return;
    free_tree(r->left);
    free_tree(r->right);
    free(r);
}

static int read_tokens(char tokens[][16], int maxtok) {
    char line[8192];
    if (!fgets(line, sizeof(line), stdin)) return -1;
    int count = 0;
    char *tok = strtok(line, " \t\r\n");
    while (tok && count < maxtok) {
        strncpy(tokens[count], tok, 15);
        tokens[count][15] = '\0';
        count++;
        tok = strtok(NULL, " \t\r\n");
    }
    return count;
}

static Node *build_tree(char tokens[][16], int tc) {
    if (tc <= 0 || strcmp(tokens[0], "null") == 0) return NULL;
    Node **q = (Node **)malloc(sizeof(Node *) * (size_t)tc);
    if (!q) { printf("Out of memory.\n"); exit(1); }
    Node *root = new_node(atoi(tokens[0]));
    int qh = 0, qt = 0, idx = 1;
    q[qt++] = root;
    while (idx < tc && qh < qt) {
        Node *cur = q[qh++];
        if (idx < tc) {
            if (strcmp(tokens[idx], "null") != 0) { cur->left = new_node(atoi(tokens[idx])); q[qt++] = cur->left; }
            idx++;
        }
        if (idx < tc) {
            if (strcmp(tokens[idx], "null") != 0) { cur->right = new_node(atoi(tokens[idx])); q[qt++] = cur->right; }
            idx++;
        }
    }
    free(q);
    return root;
}

int main(void) {
    static char tokens[1024][16];
    printf("Enter level-order tokens: ");
    int tc = read_tokens(tokens, 1024);
    if (tc < 0) { printf("Invalid input.\n"); return 1; }
    Node *root = build_tree(tokens, tc);

    if (!root) {
        printf("\n");
        return 0;
    }
    Node **q = (Node **)malloc(sizeof(Node *) * (size_t)(tc + 1));
    if (!q) { printf("Out of memory.\n"); free_tree(root); return 1; }
    int qh = 0, qt = 0;
    q[qt++] = root;
    while (qh < qt) {
        int level_size = qt - qh, first = 1;
        for (int i = 0; i < level_size; i++) {
            Node *cur = q[qh++];
            printf("%s%d", first ? "" : " ", cur->val);
            first = 0;
            if (cur->left) q[qt++] = cur->left;
            if (cur->right) q[qt++] = cur->right;
        }
        printf("\n");
    }
    free(q);
    free_tree(root);
    return 0;
}
