#include <stdio.h>
#include <stdlib.h>

#define T 3  


struct BTreeNode {
    int keys[2*T-1];
    struct BTreeNode *children[2*T];
    int n;     
    int leaf;  
};

struct BTreeNode* createNode(int leaf) {
    struct BTreeNode* node = (struct BTreeNode*)malloc(sizeof(struct BTreeNode));
    node->leaf = leaf;
    node->n = 0;
    return node;
}

void traverse(struct BTreeNode* root) {
    int i;
    for (i = 0; i < root->n; i++) {
        if (!root->leaf)
            traverse(root->children[i]);
        printf("%d ", root->keys[i]);
    }
    if (!root->leaf)
        traverse(root->children[i]);
}

void splitChild(struct BTreeNode* x, int i, struct BTreeNode* y) {
    struct BTreeNode* z = createNode(y->leaf);
    z->n = T - 1;

    for (int j = 0; j < T-1; j++)
        z->keys[j] = y->keys[j+T];

    if (!y->leaf) {
        for (int j = 0; j < T; j++)
            z->children[j] = y->children[j+T];
    }

    y->n = T - 1;

    for (int j = x->n; j >= i+1; j--)
        x->children[j+1] = x->children[j];

    x->children[i+1] = z;

    for (int j = x->n-1; j >= i; j--)
        x->keys[j+1] = x->keys[j];

    x->keys[i] = y->keys[T-1];
    x->n++;
}

void insertNonFull(struct BTreeNode* x, int k) {
    int i = x->n - 1;

    if (x->leaf) {
        while (i >= 0 && k < x->keys[i]) {
            x->keys[i+1] = x->keys[i];
            i--;
        }
        x->keys[i+1] = k;
        x->n++;
    } else {
        while (i >= 0 && k < x->keys[i])
            i--;

        if (x->children[i+1]->n == 2*T-1) {
            splitChild(x, i+1, x->children[i+1]);
            if (k > x->keys[i+1])
                i++;
        }
        insertNonFull(x->children[i+1], k);
    }
}

struct BTreeNode* insert(struct BTreeNode* root, int k) {
    if (root == NULL) {
        root = createNode(1);
        root->keys[0] = k;
        root->n = 1;
        return root;
    }

    if (root->n == 2*T-1) {
        struct BTreeNode* s = createNode(0);
        s->children[0] = root;

        splitChild(s, 0, root);

        int i = 0;
        if (k > s->keys[0])
            i++;

        insertNonFull(s->children[i], k);

        return s;
    } else {
        insertNonFull(root, k);
        return root;
    }
}


int main() {
    struct BTreeNode* root = NULL;

    int values[] = {10, 20, 5, 6, 12, 30, 7, 17};
    int n = sizeof(values)/sizeof(values[0]);

    for (int i = 0; i < n; i++)
        root = insert(root, values[i]);

    printf("B-Tree traversal:\n");
    traverse(root);

    return 0;
}