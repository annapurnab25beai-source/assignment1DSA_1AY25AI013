
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *head = NULL;

void insertFront(int x)
{
    struct Node *p =(Node*)malloc(sizeof(struct Node));
    p->data = x;
    p->next = head;
    head = p;
}

void insertEnd(int x)
{
    struct Node *p = (Node*) malloc(sizeof(struct Node));
    struct Node *t = head;

    p->data = x;
    p->next = NULL;

    if (head == NULL)
        head = p;
    else
    {
        while (t->next != NULL)
            t = t->next;
        t->next = p;
    }
}

void insertAfter(int key, int x)
{
    struct Node *t = head;

    while (t != NULL && t->data != key)
        t = t->next;

    if (t == NULL)
    {
        printf("Key not found\n");
        return;
    }

    struct Node *p = (Node*) malloc(sizeof(struct Node));
    p->data = x;
    p->next = t->next;
    t->next = p;
}

void deleteKey(int key)
{
    struct Node *t = head, *prev = NULL;

    while (t != NULL && t->data != key)
    {
        prev = t;
        t = t->next;
    }

    if (t == NULL)
    {
        printf("Key not found\n");
        return;
    }

    if (prev == NULL)
        head = t->next;
    else
        prev->next = t->next;

    free(t);
    printf("Deleted successfully\n");
}

void search(int key)
{
    struct Node *t = head;
    int pos = 1;

    while (t != NULL)
    {
        if (t->data == key)
        {
            printf("Found at position %d\n", pos);
            return;
        }

        t = t->next;
        pos++;
    }

    printf("Not found\n");
}

void display()
{
    struct Node *t = head;

    printf("List: ");

    while (t != NULL)
    {
        printf("%d -> ", t->data);
        t = t->next;
    }

    printf("NULL\n");
}

void length()
{
    struct Node *t = head;
    int count = 0;

    while (t != NULL)
    {
        count++;
        t = t->next;
    }

    printf("Length = %d\n", count);
}

void reverse()
{
    struct Node *lead = NULL;
    struct Node *middle = head;
    struct Node *trail = NULL;

    while (middle != NULL)
    {
        lead = middle->next;
        middle->next = trail;
        trail = middle;
        middle = lead;
    }

    head = trail;
    printf("List reversed\n");
}

void concatenate()
{
    struct Node *head2 = NULL, *t;
    int n, x;

    printf("Number of nodes in second list: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("Enter value: ");
        scanf("%d", &x);

        struct Node *p = (Node*)malloc(sizeof(struct Node));
        p->data = x;
        p->next = NULL;

        if (head2 == NULL)
            head2 = p;
        else
        {
            t = head2;
            while (t->next != NULL)
                t = t->next;
            t->next = p;
        }
    }

    if (head == NULL)
        head = head2;
    else
    {
        t = head;
        while (t->next != NULL)
            t = t->next;
        t->next = head2;
    }

    printf("Lists concatenated\n");
}

int main()
{
    int ch, x, key;

    while (1)
    {
        printf("\n1.Insert Front\n2.Insert End\n");
        printf("3.Insert After\n4.Delete\n5.Search\n");
        printf("6.Display\n7.Length\n8.Reverse\n");
        printf("9.Concatenate\n10.Exit\n");

        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                scanf("%d", &x);
                insertFront(x);
                break;

            case 2:
                scanf("%d", &x);
                insertEnd(x);
                break;

            case 3:
                scanf("%d%d", &key, &x);
                insertAfter(key, x);
                break;

            case 4:
                scanf("%d", &key);
                deleteKey(key);
                break;

            case 5:
                scanf("%d", &key);
                search(key);
                break;

            case 6:
                display();
                break;

            case 7:
                length();
                break;

            case 8:
                reverse();
                break;

            case 9:
                concatenate();
                break;

            case 10:
                while (head != NULL)
                {
                    struct Node *t = head;
                    head = head->next;
                    free(t);
                }
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}

