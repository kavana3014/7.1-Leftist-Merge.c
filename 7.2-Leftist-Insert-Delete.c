#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int npl;
    struct Node *left, *right;
};

struct Node* newNode(int x) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x; n->npl = 0;
    n->left = n->right = NULL;
    return n;
}

int getNPL(struct Node* root) {
    return root ? root->npl : -1;
}

struct Node* merge(struct Node* h1, struct Node* h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;
    if (h1->data > h2->data) {
        struct Node* t = h1; h1 = h2; h2 = t;
    }
    h1->right = merge(h1->right, h2);
    if (getNPL(h1->left) < getNPL(h1->right)) {
        struct Node* t = h1->left;
        h1->left = h1->right;
        h1->right = t;
    }
    h1->npl = getNPL(h1->right) + 1;
    return h1;
}

// Insert = Merge with single node heap
struct Node* insertNode(struct Node* root, int x) {
    return merge(root, newNode(x));
}

// Delete-Min = Remove root, merge its children
struct Node* deleteMin(struct Node* root) {
    if (root == NULL) { printf("Heap Empty\n"); return NULL; }
    printf("Deleted Min: %d\n", root->data);
    struct Node* newRoot = merge(root->left, root->right);
    free(root);
    return newRoot;
}

void preorder(struct Node* root) {
    if (root) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

int main() {
    struct Node* root = NULL;
    int ch, x;
    while (1) {
        printf("\n1.Insert 2.Delete-Min 3.Display 4.Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) { printf("Enter value: "); scanf("%d", &x); root = insertNode(root, x); }
        else if (ch == 2) root = deleteMin(root);
        else if (ch == 3) { printf("Preorder: "); preorder(root); printf("\n"); }
        else break;
    }
    return 0;
}
