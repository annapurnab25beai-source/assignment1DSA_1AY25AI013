
#include <stdio.h>
#define MAX 20

int a[MAX][MAX], visited[MAX], n;
int q[MAX], front, rear;
int dfn[MAX], low[MAX], parent[MAX], timer;
int ap[MAX];

void dfs(int v)
{
    int i;
    visited[v] = 1;
    printf("%d ", v);

    for(i=0;i<n;i++)
        if(a[v][i] && !visited[i])
            dfs(i);
}

void bfs(int v)
{
    int i;
    front=rear=0;
    for(i=0;i<n;i++) visited[i]=0;

    visited[v]=1;
    q[rear++]=v;

    while(front<rear)
    {
        v=q[front++];
        printf("%d ",v);

        for(i=0;i<n;i++)
            if(a[v][i] && !visited[i])
            {
                visited[i]=1;
                q[rear++]=i;
            }
    }
}

void components()
{
    int i,c=0;
    for(i=0;i<n;i++) visited[i]=0;

    for(i=0;i<n;i++)
        if(!visited[i])
        {
            c++;
            printf("\nComponent %d: ",c);
            dfs(i);
        }

    printf("\nTotal components = %d\n",c);
}

void dfsTree(int v,int *count)
{
    int i;
    visited[v]=1;

    for(i=0;i<n;i++)
        if(a[v][i] && !visited[i])
        {
            printf("%d - %d\n",v,i);
            (*count)++;
            dfsTree(i,count);
        }
}

void bfsTree(int v,int *count)
{
    int i;
    front=rear=0;
    for(i=0;i<n;i++) visited[i]=0;

    visited[v]=1;
    q[rear++]=v;

    while(front<rear)
    {
        v=q[front++];

        for(i=0;i<n;i++)
            if(a[v][i] && !visited[i])
            {
                visited[i]=1;
                printf("%d - %d\n",v,i);
                (*count)++;
                q[rear++]=i;
            }
    }
}

/* Articulation points */
void articulation(int u)
{
    int i, children=0;
    visited[u]=1;
    dfn[u]=low[u]=++timer;

    for(i=0;i<n;i++)
    {
        if(a[u][i])
        {
            if(!visited[i])
            {
                children++;
                parent[i]=u;
                articulation(i);

                if(low[i]<low[u])
                    low[u]=low[i];

                if(parent[u]==-1 && children>1)
                    ap[u]=1;

                if(parent[u]!=-1 && low[i]>=dfn[u])
                    ap[u]=1;
            }
            else if(i!=parent[u] && dfn[i]<low[u])
                low[u]=dfn[i];
        }
    }
}

int main()
{
    int i,j,e,u,v,x,y,c;

    printf("Enter vertices and edges: ");
    scanf("%d%d",&n,&e);

    printf("Enter edges:\n");
    for(i=0;i<e;i++)
    {
        scanf("%d%d",&u,&v);
        a[u][v]=a[v][u]=1;
    }

    for(i=0;i<n;i++) visited[i]=0;
    printf("\nDFS: ");
    dfs(0);

    printf("\nBFS: ");
    bfs(0);

    printf("\n\nConnected Components:");
    components();

    for(i=0;i<n;i++) visited[i]=0;
    c=0;
    printf("\nDFS Spanning Tree Edges:\n");
    dfsTree(0,&c);
    printf("Number of edges = %d\n",c);

    c=0;
    printf("\nBFS Spanning Tree Edges:\n");
    bfsTree(0,&c);
    printf("Number of edges = %d\n",c);

    for(i=0;i<n;i++)
    {
        visited[i]=0;
        parent[i]=-1;
        ap[i]=0;
    }

    timer=0;
    for(i=0;i<n;i++)
        if(!visited[i])
            articulation(i);

    printf("\nArticulation Points: ");
    for(i=0;i<n;i++)
        if(ap[i]) printf("%d ",i);

    return 0;
}

