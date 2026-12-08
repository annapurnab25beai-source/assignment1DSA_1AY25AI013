#include <stdio.h>
#include <stdlib.h>

struct node {
    char data;
    struct node *left, *right;
};

struct node *q[100], *stack[100];
int f=0, r=0, top=-1;

struct node *newnode(char x)
{
    struct node *p= (struct node*)malloc(sizeof(struct node));
    p->data=x;
    p->left=p->right=NULL;
    return p;
}

struct node *build()
{
    char x;
    struct node *root, *p;

    scanf(" %c",&x);
    if(x=='#') return NULL;

    root=newnode(x);
    q[r++]=root;

    while(f<r)
    {
        p=q[f++];

        scanf(" %c",&x);
        if(x!='#') {
            p->left=newnode(x);
            q[r++]=p->left;
        }

        scanf(" %c",&x);
        if(x!='#') {
            p->right=newnode(x);
            q[r++]=p->right;
        }
    }
    return root;
}

void pre(struct node *p)
{
    if(p) {
        printf("%c ",p->data);
        pre(p->left);
        pre(p->right);
    }
}

void in(struct node *p)
{
    if(p) {
        in(p->left);
        printf("%c ",p->data);
        in(p->right);
    }
}

void post(struct node *p)
{
    if(p) {
        post(p->left);
        post(p->right);
        printf("%c ",p->data);
    }
}

void iter(struct node *p)
{
    while(p || top!=-1) {
        while(p) {
            stack[++top]=p;
            p=p->left;
        }
        p=stack[top--];
        printf("%c ",p->data);
        p=p->right;
    }
}

void level(struct node *p)
{
    int i=0,j=0;
    if(!p) return;

    q[j++]=p;
    while(i<j) {
        p=q[i++];
        printf("%c ",p->data);
        if(p->left) q[j++]=p->left;
        if(p->right) q[j++]=p->right;
    }
}

int count(struct node *p)
{
    if(!p) return 0;
    return 1+count(p->left)+count(p->right);
}

int leaf(struct node *p)
{
    if(!p) return 0;
    if(!p->left && !p->right) return 1;
    return leaf(p->left)+leaf(p->right);
}

int two(struct node *p)
{
    if(!p) return 0;
    return (p->left!=NULL && p->right!=NULL)
           +two(p->left)+two(p->right);
}

int ht(struct node *p)
{
    int a,b;
    if(!p) return 0;
    a=ht(p->left);
    b=ht(p->right);
    return 1+(a>b?a:b);
}

int isfull(struct node *p)
{
    if(!p) return 1;
    if(!p->left && !p->right) return 1;
    if(p->left && p->right)
        return isfull(p->left) && isfull(p->right);
    return 0;
}

int main()
{
    struct node *root;
    int n,l,d,h;

    printf("Enter tree: ");
    root=build();

    printf("\nPreorder: "); pre(root);
    printf("\nInorder: "); in(root);
    printf("\nPostorder: "); post(root);
    printf("\nIterative Inorder: "); iter(root);
    printf("\nLevel Order: "); level(root);

    n=count(root);
    l=leaf(root);
    d=two(root);
    h=ht(root);

    printf("\nNodes = %d",n);
    printf("\nLeaves = %d",l);
    printf("\nDegree 2 = %d",d);
    printf("\nHeight = %d",h);
    printf("\n n0 = n2+1 : %s",l==d+1?"Yes":"No");
    printf("\nMaximum Nodes = %d",(1<<h)-1);
    printf("\nFull Tree = %s",isfull(root)?"Yes":"No");

    return 0;
}

