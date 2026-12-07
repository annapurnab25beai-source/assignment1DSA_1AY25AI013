#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char         ch;
    struct Node *next;
} Node;

static Node *new_node(char c)
{
    Node *n = (Node*)malloc(sizeof *n);
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->ch   = c;
    n->next = NULL;
    return n;
}

typedef struct { Node *top; } Stack;

static void push(Stack *s, char c)
{
    Node *n = new_node(c);
    n->next = s->top;
    s->top  = n;
}

static char pop(Stack *s)
{
    Node *n = s->top;
    char  c = n->ch;
    s->top  = n->next;
    free(n);
    return c;
}

static void stack_free(Stack *s)
{
    while (s->top) pop(s);
}

typedef struct { Node *front, *rear; } Queue;

static void enqueue(Queue *q, char c)
{
    Node *n = new_node(c);
    if (q->rear) q->rear->next = n;
    else         q->front      = n;
    q->rear = n;
}

static char dequeue(Queue *q)
{
    Node *n = q->front;
    char  c = n->ch;
    q->front = n->next;
    if (!q->front) q->rear = NULL;
    free(n);
    return c;
}

static void queue_free(Queue *q)
{
    while (q->front) dequeue(q);
}

static void print_stack(const Stack *s)
{
    printf("  Stack (top -> bottom):   ");
    for (Node *p = s->top; p; p = p->next)
        printf("%c%s", p->ch, p->next ? " -> " : "");
    printf("\n");
}

static void print_queue(const Queue *q)
{
    printf("  Queue (front -> rear):   ");
    for (Node *p = q->front; p; p = p->next)
        printf("%c%s", p->ch, p->next ? " -> " : "");
    printf("\n");
}

static int is_palindrome(const char *word)
{
    Stack s = { NULL };
    Queue q = { NULL, NULL };

    for (size_t i = 0; word[i]; i++) {
        push(&s, word[i]);
        enqueue(&q, word[i]);
    }
    print_stack(&s);
    print_queue(&q);

    printf("  Step  Pop  Dequeue  Match\n");
    int result = 1, step = 1;
    while (s.top && q.front) {
        char a = pop(&s);
        char b = dequeue(&q);
        int  ok = (a == b);
        printf("  %4d   %c      %c     %s\n", step++, a, b, ok ? "yes" : "NO");
        if (!ok) { result = 0; break; }
    }

    stack_free(&s);
    queue_free(&q);
    printf("  All nodes freed (stack top=%s, queue front=%s)\n",
           s.top ? "non-NULL" : "NULL", q.front ? "non-NULL" : "NULL");
    return result;
}

static void check(const char *word)
{
    printf("\n========================================\n");
    printf("Word: \"%s\"\n", word);
    if (word[0] == '\0') {
        printf("  Empty word - nothing to check.\n");
        return;
    }
    int r = is_palindrome(word);
    printf("Result: \"%s\" is %sa palindrome.\n", word, r ? "" : "NOT ");
}

int main(int argc, char **argv)
{
    if (argc > 1) {
        for (int i = 1; i < argc; i++) check(argv[i]);
        return 0;
    }

    check("level");
    check("queue");

    char line[256];
    printf("\nEnter a word (blank line or EOF to quit): ");
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') break;
        check(line);
        printf("\nEnter a word (blank line or EOF to quit): ");
    }
    printf("\n");
    return 0;
}
