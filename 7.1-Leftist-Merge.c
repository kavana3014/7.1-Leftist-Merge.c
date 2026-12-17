#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int npl; // null path length
    struct Node *left, *right;
};

struct Node* newNode(int x) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x;
    n->npl = 0;
    n->left = n->right = NULL;
    return n;
}

int getNPL(struct Node* root) {
    return root ? root->npl : -1;
}

// Merge two leftist heaps (Min-Heap)
struct Node* merge(struct Node* h1, struct Node* h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    // Ensure h1 has smaller root
    if (h1->data > h2->data) {
        struct Node* temp = h1;
        h1 = h2;
        h2 = temp;
    }

    // Merge h1->right with h2
    h1->right = merge(h1->right, h2);

    // Swap if leftist property violated
    if (getNPL(h1->left) < getNPL(h1->right)) {
        struct Node* temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = getNPL(h1->right) + 1;
    return h1;
}

void inorder(struct Node* root) {
    if (root) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main() {
    // Heap 1: 10, 20, 30
    struct Node* h1 = newNode(10);
    h1->left = newNode(20);
    h1->right = newNode(30);

    // Heap 2: 5, 15, 25
    struct Node* h2 = newNode(5);
    h2->left = newNode(15);
    h2->right = newNode(25);

    struct Node* merged = merge(h1, h2);
    printf("Inorder of merged heap: ");
    inorder(merged);
    printf("\nRoot (Min): %d\n", merged->data);
    return 0;
}
