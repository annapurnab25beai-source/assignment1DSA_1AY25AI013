#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *llink;
    int data;
    struct node *rlink;
};

typedef struct node Node;

Node *head;

Node *makeNode(int value)
{
    Node *p = (Node *)malloc(sizeof(Node));
    p->data = value;
    p->llink = p;
    p->rlink = p;
    return p;
}

void dinsert(Node *node, Node *newnode)
{
    newnode->llink = node;
    newnode->rlink = node->rlink;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}

void ddelete(Node *node, Node *deleted)
{
    if (node == deleted) {
        printf("Deletion of head node not permitted.\n");
        return;
    }
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    printf("Deleted %d\n", deleted->data);
    free(deleted);
}

Node *find(int value)
{
    Node *p = head->rlink;
    while (p != head) {
        if (p->data == value)
            return p;
        p = p->rlink;
    }
    return NULL;
}

void display(void)
{
    Node *p;

    if (head->rlink == head) {
        printf("List is empty (head->llink = head->rlink = head)\n");
        return;
    }

    printf("Forward : ");
    p = head->rlink;
    while (p != head) {
        printf("%d ", p->data);
        p = p->rlink;
    }

    printf("\nBackward: ");
    p = head->llink;
    while (p != head) {
        printf("%d ", p->data);
        p = p->llink;
    }
    printf("\n");
}

void verify(void)
{
    Node *p = head;
    int ok = 1;

    do {
        if (p != p->llink->rlink || p != p->rlink->llink)
            ok = 0;
        p = p->rlink;
    } while (p != head);

    if (ok)
        printf("Verify: OK (ptr == ptr->llink->rlink == ptr->rlink->llink)\n");
    else
        printf("Verify: FAILED\n");
}

int main(void)
{
    head = makeNode(0);

    printf("--- Empty list ---\n");
    display();
    verify();

    printf("\n--- Insert 10, 20, 30 ---\n");
    dinsert(head->llink, makeNode(10));
    dinsert(head->llink, makeNode(20));
    dinsert(head->llink, makeNode(30));
    display();
    verify();

    printf("\n--- Insert 25 after 20 ---\n");
    dinsert(find(20), makeNode(25));
    display();
    verify();

    printf("\n--- Delete 20 ---\n");
    ddelete(head, find(20));
    display();
    verify();

    printf("\n--- Try deleting the head ---\n");
    ddelete(head, head);
    display();
    verify();

    printf("\n--- Delete everything ---\n");
    while (head->rlink != head)
        ddelete(head, head->rlink);
    display();
    verify();

    free(head);
    return 0;
}
