
#include <stdio.h>

#define MEMORY_SIZE 12

int memory[MEMORY_SIZE];
int top[10], boundary[10];
int n;

// Display memory status
void display()
{
    int i;

    printf("\nTop: ");
    for (i = 0; i < n; i++)
        printf("%d ", top[i]);

    printf("\nBoundary: ");
    for (i = 0; i < n; i++)
        printf("%d ", boundary[i]);

    printf("\nMemory: ");
    for (i = 0; i < MEMORY_SIZE; i++)
    {
        if (memory[i] == -1)
            printf("- ");
        else
            printf("%d ", memory[i]);
    }

    printf("\n");
}

// Shift stacks to find free space
int stack_full(int s)
{
    int i, j;

    // Look towards right
    for (i = s + 1; i < n; i++)
    {
        if (top[i] < boundary[i])
        {
            // Shift neighbouring stacks right
            for (j = i - 1; j >= s; j--)
            {
                int k;
                for (k = top[j]; k > boundary[j]; k--)
                    memory[k + 1] = memory[k];

                top[j]++;
                boundary[j]++;
            }

            return 0;
        }
    }

    // Look towards left
    for (i = s - 1; i >= 0; i--)
    {
        if (top[i] > (i == 0 ? -1 : boundary[i - 1]))
        {
            for (j = i + 1; j <= s; j++)
            {
                int k;
                for (k = boundary[j]; k < top[j]; k++)
                    memory[k - 1] = memory[k];

                top[j]--;
                boundary[j]--;
            }

            return 0;
        }
    }

    printf("Memory full!\n");
    return 1;
}

// Push operation
void add(int s, int item)
{
    if (s < 0 || s >= n)
    {
        printf("Invalid stack number!\n");
        return;
    }

    if (top[s] == boundary[s])
    {
        if (stack_full(s))
            return;
    }

    memory[++top[s]] = item;

    printf("\nPushed %d into stack %d\n", item, s);
    display();
}
 void pop(int s)
{
    if (s < 0 || s >= n)
    {
        printf("Invalid stack number!\n");
        return;
    }

    if (top[s] == (s == 0 ? -1 : boundary[s - 1]))
    {
        printf("Stack %d is empty!\n", s);
        return;
    }

    printf("\nDeleted element: %d from stack %d\n",
           memory[top[s]], s);

    memory[top[s]--] = -1;

    display();
}

int main()
{
    int i, choice, s, item;

    printf("Enter number of stacks: ");
    scanf("%d", &n);

    if (n < 1 || n > MEMORY_SIZE)
    {
        printf("Invalid number of stacks!\n");
        return 0;
    }

    // Initialize memory
    for (i = 0; i < MEMORY_SIZE; i++)
        memory[i] = -1;

    // Initialize stack boundaries
    for (i = 0; i < n; i++)
    {
        boundary[i] = ((i + 1) * MEMORY_SIZE / n) - 1;
        top[i] = (i == 0) ? -1 :
                 (i * MEMORY_SIZE / n) - 1;
    }

    display();

    while (1)
    {
        printf("\n1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter stack number (0 to %d): ", n - 1);
                scanf("%d", &s);

                printf("Enter item: ");
                scanf("%d", &item);

                add(s, item);
                break;

            case 2:
                printf("Enter stack number: ");
                scanf("%d", &s);

                pop(s);
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

