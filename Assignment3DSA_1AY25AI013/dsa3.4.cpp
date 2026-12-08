#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    bool left_thread;
    struct Node *left_child;
    char data;
    struct Node *right_child;
    bool right_thread;
} Node;

Node* create_node(char data) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = data;
    temp->left_thread = true;
    temp->right_thread = true;
    temp->left_child = temp;
    temp->right_child = temp;
    return temp;
}

Node* create_head() {
    Node* head = create_node('#'); 
    head->left_thread = true;
    head->right_thread = false;
    head->left_child = head;
    head->right_child = head;
    return head;
}

Node* insucc(Node* tree) {
    Node* temp = tree->right_child;
    if (!tree->right_thread) {
        while (!temp->left_thread) {
            temp = temp->left_child;
        }
    }
    return temp;
}

void tinorder(Node* head) {
    Node* temp = head;
    while (true) {
        temp = insucc(temp);
        if (temp == head) break;
        printf("%c ", temp->data);
    }
    printf("\n");
}

void insert_left(Node* parent, Node* child) {
    child->left_child = parent->left_child;
    child->left_thread = parent->left_thread;
    child->right_child = parent;
    child->right_thread = true;

    parent->left_child = child;
    parent->left_thread = false;

    if (!child->left_thread) {
        Node* temp = child->left_child;
        while (!temp->right_thread) temp = temp->right_child;
        temp->right_child = child;
    }
}
void insert_right(Node* parent, Node* child) {
    child->right_child = parent->right_child;
    child->right_thread = parent->right_thread;
    child->left_child = parent;
    child->left_thread = true;

    parent->right_child = child;
    parent->right_thread = false;

    if (!child->right_thread) {
        Node* temp = insucc(child);
        temp->left_child = child;
    }
}
const char* node_label(Node* n, Node* head, char* buf) {
    if (n == head) return "HEAD";
    buf[0] = n->data;
    buf[1] = '\0';
    return buf;
}

int print_and_count_threads(Node* head) {
    int thread_count = 0;
    char lbuf[2], rbuf[2];
    Node* curr = insucc(head);

    printf("Node | Left Link        | Right Link\n");
    printf("-----+------------------+------------------\n");
    while (curr != head) {
        if (curr->left_thread) thread_count++;
        if (curr->right_thread) thread_count++;

        printf("  %c  | %-6s -> %-6s | %-6s -> %-6s\n",
               curr->data,
               curr->left_thread ? "Thread" : "Child",
               node_label(curr->left_child, head, lbuf),
               curr->right_thread ? "Thread" : "Child",
               node_label(curr->right_child, head, rbuf));

        curr = insucc(curr);
    }
    return thread_count;
}
int main() {
    Node* head = create_head();

    Node *A = create_node('A'), *B = create_node('B'), *C = create_node('C');
    Node *D = create_node('D'), *E = create_node('E'), *F = create_node('F');
    Node *G = create_node('G'), *H = create_node('H'), *I = create_node('I');

    insert_left(head, A);
    insert_left(A, B);
    insert_right(A, C);
    insert_left(B, D);
    insert_right(B, E);
    insert_left(C, F);
    insert_right(C, G);
    insert_left(D, H);
    insert_right(E, I);

    int n = 9;
    printf("Ordinary tree NULL links (n + 1): %d\n\n", n + 1);

    printf("Threaded Inorder Traversal: ");
    tinorder(head);
    printf("\n");

    int threads = print_and_count_threads(head);
    printf("\nTotal threads after threading: %d\n", threads);
    printf("\n--- Inserting 'X' as right child of 'B' (which already has right subtree E) ---\n");
    Node* X = create_node('X');
    insert_right(B, X);

    printf("Updated Inorder Traversal: ");
    tinorder(head);
    threads = print_and_count_threads(head);
    printf("\nTotal threads now (10 nodes -> 11): %d\n", threads);

    return 0;
}
