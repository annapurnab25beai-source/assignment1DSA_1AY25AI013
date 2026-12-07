
#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct Node {
    int tag;
    union {
        struct {
            int row, col, value;
        } data;
        struct Node *next;
    } u;
    struct Node *right, *down;
} Node;

Node *head[MAX];
int count = 0;

Node *create() {
    Node *p = (Node*)malloc(sizeof(Node));
    count++;
    return p;
}

int main() {
    int r, c, t, i, j, row, col, val;
    int n;

    printf("Enter rows, columns and terms: ");
    scanf("%d%d%d", &r, &c, &t);

    n = (r > c) ? r : c;

    // Create head nodes
    for (i = 0; i <= n; i++) {
        head[i] = create();
        head[i]->tag = 1;
        head[i]->right = head[i];
        head[i]->down = head[i];
    }

    // Read and insert non-zero elements
    for (i = 0; i < t; i++) {
        printf("Enter row, column, value: ");
        scanf("%d%d%d", &row, &col, &val);

        Node *p = create();
        p->tag = 0;
        p->u.data.row = row;
        p->u.data.col = col;
        p->u.data.value = val;

        Node *q = head[row];
        while (q->right != head[row])
            q = q->right;
        q->right = p;
        p->right = head[row];

        q = head[col];
        while (q->down != head[col])
            q = q->down;
        q->down = p;
        p->down = head[col];
    }

    printf("\nMatrix:\n");

    for (i = 0; i < r; i++) {
        Node *p = head[i]->right;

        for (j = 0; j < c; j++) {
            if (p != head[i] && p->u.data.col == j) {
                printf("%4d", p->u.data.value);
                p = p->right;
            } else {
                printf("%4d", 0);
            }
        }
        printf("\n");
    }
    printf("\nAllocated nodes = %d\n", count);
    printf("Expected nodes = %d\n", n + t + 1);
    printf("\nColumn sums:\n");

    for (i = 0; i < c; i++) {
        int sum = 0;
        Node *p = head[i]->down;

        while (p != head[i]) {
            sum += p->u.data.value;
            p = p->down;
        }

        printf("Column %d = %d\n", i, sum);
    }

    return 0;
}

