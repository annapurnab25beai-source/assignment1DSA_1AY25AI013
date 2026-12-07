
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Job
{
    int id;
    char name[50];
};

struct Job *queue;
int front = -1, rear = -1;
int capacity = 4, count = 0;

// Initialize queue
void init()
{
    queue = (struct Job *)malloc(capacity * sizeof(struct Job));
}

// Resize queue
void resize()
{
    int newCapacity = capacity * 2;

    struct Job *newQueue =
        (struct Job *)malloc(newCapacity * sizeof(struct Job));

    for (int i = 0; i < count; i++)
    {
        newQueue[i] = queue[(front + i) % capacity];
    }

    free(queue);
    queue = newQueue;

    front = 0;
    rear = count - 1;

    printf("\nQueue resized from %d to %d\n",
           capacity, newCapacity);

    capacity = newCapacity;
}

// Add print job
void addJob()
{
    if (count == capacity)
        resize();

    struct Job j;

    printf("Enter Job ID: ");
    scanf("%d", &j.id);

    printf("Enter Job Name: ");
    scanf("%49s", j.name);

    if (count == 0)
        front = 0;

    rear = (rear + 1) % capacity;

    queue[rear] = j;
    count++;

    printf("Job added successfully!\n");
}

// Process print job
void processJob()
{
    if (count == 0)
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("Processing Job: %d - %s\n",
           queue[front].id, queue[front].name);

    front = (front + 1) % capacity;
    count--;

    if (count == 0)
        front = rear = -1;
}

// Display queue
void display()
{
    if (count == 0)
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("\nPrint Jobs:\n");

    for (int i = 0; i < count; i++)
    {
        int index = (front + i) % capacity;

        printf("Job ID: %d  Name: %s\n",
               queue[index].id, queue[index].name);
    }
}

// Show front, rear and capacity
void show()
{
    printf("\nFront = %d", front);
    printf("\nRear = %d", rear);
    printf("\nCapacity = %d", capacity);
    printf("\nNumber of Jobs = %d\n", count);
}

int main()
{
    int choice;

    init();

    while (1)
    {
        printf("\n--- PRINT SPOOLER MENU ---\n");
        printf("1. Add Job\n");
        printf("2. Process Job\n");
        printf("3. Display Queue\n");
        printf("4. Show Front, Rear and Capacity\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addJob();
                break;

            case 2:
                processJob();
                break;

            case 3:
                display();
                break;

            case 4:
                show();
                break;

            case 5:
                free(queue);
                printf("Exiting Print Spooler.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}

