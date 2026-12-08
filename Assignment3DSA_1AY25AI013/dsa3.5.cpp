
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int a[MAX][MAX], n, e, directed;

struct Node {
    int vertex;
    struct Node *next;
};

struct Node *list[MAX];
void InsertEdge(int u, int v) {
    if (u == v || a[u][v]) {
        printf("Invalid or duplicate edge!\n");
        return;
    }

    a[u][v] = 1;

    struct Node *p = (struct Node*)malloc(sizeof(struct Node));
    p->vertex = v;
    p->next = list[u];
    list[u] = p;

    if (!directed) {
        a[v][u] = 1;

        p = (struct Node*)malloc(sizeof(struct Node));
        p->vertex = u;
        p->next = list[v];
        list[v] = p;
    }
}
void DeleteEdge(int u, int v) {
    if (!a[u][v]) return;

    a[u][v] = 0;

    struct Node **p = &list[u];
    while (*p) {
        if ((*p)->vertex == v) {
            struct Node *t = *p;
            *p = t->next;
            free(t);
            break;
        }
        p = &(*p)->next;
    }

    if (!directed) {
        a[v][u] = 0;
        p = &list[v];

        while (*p) {
            if ((*p)->vertex == u) {
                struct Node *t = *p;
                *p = t->next;
                free(t);
                break;
            }
            p = &(*p)->next;
        }
    }
}
void Adjacent(int v) {
    printf("Adjacent to %d: ", v);
    for (int i = 0; i < n; i++)
        if (a[v][i]) printf("%d ", i);
    printf("\n");
}
int IsEmpty() {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j]) return 0;
    return 1;
}

int main() {
    int u, v;

    printf("Enter vertices and edges: ");
    scanf("%d%d", &n, &e);

    printf("Enter 0 for undirected, 1 for directed: ");
    scanf("%d", &directed);

    printf("Enter edges (vertices from 0 to n-1):\n");

    for (int i = 0; i < e; i++) {
        scanf("%d%d", &u, &v);

        if (u >= 0 && u < n && v >= 0 && v < n)
            InsertEdge(u, v);
        else
            printf("Invalid vertex!\n");
    }

    printf("\nAdjacency Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", a[i][j]);
        printf("\n");
}
    printf("\nAdjacency List:\n");
    for (int i = 0; i < n; i++) {
        struct Node *p = list[i];
        printf("%d -> ", i);

        while (p) {
            printf("%d ", p->vertex);
            p = p->next;
        }
        printf("\n");
    }

    int sum = 0;

    printf("\nDegrees:\n");

    for (int i = 0; i < n; i++) {
        int in = 0, out = 0;

        for (int j = 0; j < n; j++) {
            out += a[i][j];
            in += a[j][i];
        }

        if (directed)
            printf("%d: In=%d Out=%d\n", i, in, out);
        else {
            printf("%d: Degree=%d\n", i, out);
            sum += out;
        }
    }

    if (!directed)
        printf("Edges = %d\n", sum / 2);

    printf("\nIs Empty: %s", IsEmpty() ? "Yes" : "No");

    printf("\nMatrix Memory = %d cells", n * n);
    printf("\nList Memory = %d nodes", directed ? e : 2 * e);

    printf("\nSparse graph: Adjacency List is better");

    return 0;
}

