#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* insert(struct Node *root, int x) {
    if (root == NULL) {
        root = (struct Node*)malloc(sizeof(struct Node));
        root->data = x;
        root->left = root->right = NULL;
    }
    else if (x < root->data)
        root->left = insert(root->left, x);
    else if (x > root->data)
        root->right = insert(root->right, x);
    else
        printf("Duplicate not allowed\n");

    return root;
}

int search(struct Node *root, int x) {
    if (!root) return 0;
    if (root->data == x) return 1;
    if (x < root->data) return search(root->left, x);
    return search(root->right, x);
}

int iterativeSearch(struct Node *root, int x) {
    while (root) {
        if (root->data == x) return 1;
        root = (x < root->data) ? root->left : root->right;
    }
    return 0;
}

struct Node* deleteNode(struct Node *root, int x) {
    struct Node *p;

    if (!root) return NULL;

    if (x < root->data)
        root->left = deleteNode(root->left, x);
    else if (x > root->data)
        root->right = deleteNode(root->right, x);
    else {
        if (!root->left) {
            p = root->right;
            free(root);
            return p;
        }
        if (!root->right) {
            p = root->left;
            free(root);
            return p;
        }

        p = root->left;
        while (p->right) p = p->right;

        root->data = p->data;
        root->left = deleteNode(root->left, p->data);
    }
    return root;
}

void inorder(struct Node *root) {
    if (root) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int height(struct Node *root) {
    if (!root) return 0;
    int l = height(root->left);
    int r = height(root->right);
    return 1 + (l > r ? l : r);
}

int count(struct Node *root) {
    if (!root) return 0;
    return 1 + count(root->left) + count(root->right);
}

int min(struct Node *root) {
    while (root->left) root = root->left;
    return root->data;
}

int max(struct Node *root) {
    while (root->right) root = root->right;
    return root->data;
}

int main() {
    struct Node *root = NULL;
    int ch, x;

    while (1) {
        printf("\n1.Insert 2.Recursive Search 3.Iterative Search");
        printf("\n4.Delete 5.Inorder 6.Min 7.Max 8.Height");
        printf("\n9.Count 10.Exit\nChoice: ");
        scanf("%d", &ch);

        switch (ch) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &x);
            root = insert(root, x);
            break;

        case 2:
            printf("Enter value: ");
            scanf("%d", &x);
            printf(search(root, x) ? "Found\n" : "Not Found\n");
            break;

        case 3:
            printf("Enter value: ");
            scanf("%d", &x);
            printf(iterativeSearch(root, x) ? "Found\n" : "Not Found\n");
            break;

        case 4:
            printf("Enter value: ");
            scanf("%d", &x);
            if (search(root, x)) {
                root = deleteNode(root, x);
                printf("Deleted\n");
            } else printf("Not Found\n");
            break;

        case 5:
            inorder(root);
            printf("\n");
            break;

        case 6:
            if (root) printf("Minimum = %d\n", min(root));
            else printf("Tree empty\n");
            break;

        case 7:
            if (root) printf("Maximum = %d\n", max(root));
            else printf("Tree empty\n");
            break;

        case 8:
            printf("Height = %d\n", height(root));
            break;

        case 9:
            printf("Nodes = %d\n", count(root));
            break;

        case 10:
            return 0;
        }
    }
}

