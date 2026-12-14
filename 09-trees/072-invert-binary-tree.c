/*
 * 072. Invert Binary Tree (Easy)
 * Input: level-order tokens (null = missing). Print the inverted tree
 * as level-order tokens (trailing nulls omitted).
 *
 * Pattern: Swap left/right children recursively
 * Sample Input:
 * 4 2 7 1 3 6 9
 * Sample Output:
 * 4 7 2 9 6 3 1
 * Solved — swap left/right children recursively, then level-order print, O(n).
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

static Node *invert(Node *r) {
    if (!r) return NULL;
    Node *t = r->left;
    r->left = invert(r->right);
    r->right = invert(t);
    return r;
}

int main(void) {
    static char tokens[1024][16];
    static char out[4096][16];
    printf("Enter level-order tokens: ");
    int tc = read_tokens(tokens, 1024);
    if (tc < 0) { printf("Invalid input.\n"); return 1; }
    Node *root = invert(build_tree(tokens, tc));

    int oc = 0;
    if (root) {
        int cap = 2 * tc + 5;
        Node **q = (Node **)malloc(sizeof(Node *) * (size_t)cap);
        if (!q) { printf("Out of memory.\n"); free_tree(root); return 1; }
        int qh = 0, qt = 0;
        q[qt++] = root;
        while (qh < qt && oc < 4096) {
            Node *cur = q[qh++];
            if (cur) {
                snprintf(out[oc++], 16, "%d", cur->val);
                q[qt++] = cur->left;
                q[qt++] = cur->right;
            } else {
                strcpy(out[oc++], "null");
            }
        }
        free(q);
        while (oc > 0 && strcmp(out[oc - 1], "null") == 0) oc--;
    }
    for (int i = 0; i < oc; i++) printf("%s%s", i ? " " : "", out[i]);
    printf("\n");
    free_tree(root);
    return 0;
}
