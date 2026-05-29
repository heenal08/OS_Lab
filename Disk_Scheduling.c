#include <stdio.h>
#include <stdlib.h>

void sort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (arr[i] > arr[j])
            {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// FCFS
void fcfs(int req[], int n, int head)
{
    int seek = 0;

    printf("\nFCFS Order: %d ", head);

    for (int i = 0; i < n; i++)
    {
        seek += abs(req[i] - head);
        head = req[i];

        printf("-> %d ", head);
    }

    printf("\nTotal Seek Time = %d\n", seek);
}

// SSTF
void sstf(int req[], int n, int head)
{
    int visited[n], seek = 0;

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    printf("\nSSTF Order: %d ", head);

    for (int i = 0; i < n; i++)
    {
        int min = 9999, index = -1;

        for (int j = 0; j < n; j++)
        {
            if (!visited[j] &&
                abs(req[j] - head) < min)
            {
                min = abs(req[j] - head);
                index = j;
            }
        }

        visited[index] = 1;
        seek += abs(req[index] - head);
        head = req[index];

        printf("-> %d ", head);
    }

    printf("\nTotal Seek Time = %d\n", seek);
}

// SCAN
void scan(int req[], int n, int head, int diskSize)
{
    sort(req, n);

    int seek = 0;
    int i;

    printf("\nSCAN Order: %d ", head);

    // Move right first
    for (i = 0; i < n; i++)
    {
        if (req[i] >= head)
            break;
    }

    for (int j = i; j < n; j++)
    {
        seek += abs(req[j] - head);
        head = req[j];

        printf("-> %d ", head);
    }

    // Move to disk end
    seek += abs((diskSize - 1) - head);
    head = diskSize - 1;

    // Reverse direction
    for (int j = i - 1; j >= 0; j--)
    {
        seek += abs(req[j] - head);
        head = req[j];

        printf("-> %d ", head);
    }

    printf("\nTotal Seek Time = %d\n", seek);
}

// C-LOOK
void clook(int req[], int n, int head)
{
    sort(req, n);

    int seek = 0;
    int i;

    printf("\nC-LOOK Order: %d ", head);

    for (i = 0; i < n; i++)
    {
        if (req[i] >= head)
            break;
    }

    // Move right
    for (int j = i; j < n; j++)
    {
        seek += abs(req[j] - head);
        head = req[j];

        printf("-> %d ", head);
    }

    // Jump to beginning
    if (i > 0)
    {
        seek += abs(head - req[0]);
        head = req[0];

        printf("-> %d ", head);
    }

    // Continue right
    for (int j = 1; j < i; j++)
    {
        seek += abs(req[j] - head);
        head = req[j];

        printf("-> %d ", head);
    }

    printf("\nTotal Seek Time = %d\n", seek);
}

int main()
{
    int n, head, diskSize;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    int req[n];

    printf("Enter request queue:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &diskSize);

    fcfs(req, n, head);
    sstf(req, n, head);
    scan(req, n, head, diskSize);
    clook(req, n, head);

    return 0;
}
