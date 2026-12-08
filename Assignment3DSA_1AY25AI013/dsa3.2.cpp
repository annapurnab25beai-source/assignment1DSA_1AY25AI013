#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char data;
    struct Node *left, *right;
};

char pre[50], in[50];
int k = 0;

struct Node* build(int s, int e) {
    if (s > e) return NULL;

    char x = pre[k++];
    int i;

    for (i = s; i <= e; i++)
        if (in[i] == x) break;

    if (i > e) return NULL;

    struct Node *p = (struct Node*)malloc(sizeof(struct Node));
    p->data = x;
    p->left = build(s, i - 1);
    p->right = build(i + 1, e);

    return p;
}

void postorder(struct Node *p) {
    if (p) {
        postorder(p->left);
        postorder(p->right);
        printf("%c", p->data);
    }
}

void preorder(struct Node *p) {
    if (p) {
        printf("%c", p->data);
        preorder(p->left);
        preorder(p->right);
    }
}

void inorder(struct Node *p) {
    if (p) {
        inorder(p->left);
        printf("%c", p->data);
        inorder(p->right);
    }
}

// Store tree in array
char a[100];

void store(struct Node *p, int i) {
    if (p == NULL || i >= 100) return;

    a[i] = p->data;
    store(p->left, 2 * i);
    store(p->right, 2 * i + 1);
}

int main() {
    struct Node *root;
    int n, i, used = 0, max = 0;

    printf("Enter Preorder: ");
    scanf("%s", pre);

    printf("Enter Inorder: ");
    scanf("%s", in);

    n = strlen(pre);

    if (n != strlen(in)) {
        printf("Invalid input");
        return 0;
    }

    // Check distinct and matching characters
    for (i = 0; i < n; i++) {
        if (strchr(in, pre[i]) == NULL ||
            strchr(pre + i + 1, pre[i]) != NULL) {
            printf("Invalid input");
            return 0;
        }
    }

    for (i = 0; i < n; i++) {
        if (strchr(pre, in[i]) == NULL) {
            printf("Invalid input");
            return 0;
        }
    }

    root = build(0, n - 1);

    printf("\nPostorder: ");
    postorder(root);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nInorder: ");
    inorder(root);

    // Array representation
    for (i = 0; i < 100; i++)
        a[i] = ' ';

    store(root, 1);

    printf("\n\nArray representation:\n");
    for (i = 1; i < 100; i++) {
        if (a[i] != ' ') {
            printf("%d = %c\n", i, a[i]);
            max = i;
            used++;
        }
    }

    printf("\nEnter index: ");
    scanf("%d", &i);

    if (i < 1 || i >= 50) {
        printf("Invalid index");
        return 0;
    }

    printf("Parent = %c\n",
           i == 1 || a[i/2] == ' ' ? '-' : a[i/2]);

    printf("Left Child = %c\n",
           a[2*i] == ' ' ? '-' : a[2*i]);

    printf("Right Child = %c\n",
           a[2*i+1] == ' ' ? '-' : a[2*i+1]);

    printf("Wasted cells = %d\n", max - used);

    return 0;
}

