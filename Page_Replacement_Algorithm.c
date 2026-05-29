#include <stdio.h>

#define MAX 50

// Function to check if page is present in frames
int search(int frames[], int n, int key)
{
    for (int i = 0; i < n; i++)
    {
        if (frames[i] == key)
            return i;
    }
    return -1;
}

// ---------------- FIFO ----------------
void FIFO(int pages[], int n, int capacity)
{
    int frames[MAX], front = 0, faults = 0;

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    printf("\nFIFO Page Replacement:\n");

    for (int i = 0; i < n; i++)
    {
        if (search(frames, capacity, pages[i]) == -1)
        {
            frames[front] = pages[i];
            front = (front + 1) % capacity;
            faults++;
        }

        printf("Page %d -> ", pages[i]);
        for (int j = 0; j < capacity; j++)
        {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
        printf("\n");
    }

    printf("Total Page Faults = %d\n", faults);
}

// ---------------- LRU ----------------
void LRU(int pages[], int n, int capacity)
{
    int frames[MAX], time[MAX];
    int faults = 0, counter = 0;

    for (int i = 0; i < capacity; i++)
    {
        frames[i] = -1;
        time[i] = 0;
    }

    printf("\nLRU Page Replacement:\n");

    for (int i = 0; i < n; i++)
    {
        int pos = search(frames, capacity, pages[i]);

        if (pos == -1)
        {
            int least = 0;

            for (int j = 1; j < capacity; j++)
            {
                if (time[j] < time[least])
                    least = j;
            }

            frames[least] = pages[i];
            faults++;
            time[least] = ++counter;
        }
        else
        {
            time[pos] = ++counter;
        }

        printf("Page %d -> ", pages[i]);
        for (int j = 0; j < capacity; j++)
        {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
        printf("\n");
    }

    printf("Total Page Faults = %d\n", faults);
}

// ---------------- Optimal ----------------
void Optimal(int pages[], int n, int capacity)
{
    int frames[MAX];
    int faults = 0;

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    printf("\nOptimal Page Replacement:\n");

    for (int i = 0; i < n; i++)
    {
        if (search(frames, capacity, pages[i]) == -1)
        {
            int pos = -1, farthest = i + 1;

            // Find empty frame
            for (int j = 0; j < capacity; j++)
            {
                if (frames[j] == -1)
                {
                    pos = j;
                    break;
                }
            }

            // If no empty frame, find optimal page to replace
            if (pos == -1)
            {
                int max = -1;

                for (int j = 0; j < capacity; j++)
                {
                    int k;

                    for (k = i + 1; k < n; k++)
                    {
                        if (frames[j] == pages[k])
                            break;
                    }

                    if (k > max)
                    {
                        max = k;
                        pos = j;
                    }
                }
            }

            frames[pos] = pages[i];
            faults++;
        }

        printf("Page %d -> ", pages[i]);
        for (int j = 0; j < capacity; j++)
        {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
        printf("\n");
    }

    printf("Total Page Faults = %d\n", faults);
}

// ---------------- Main Function ----------------
int main()
{
    int pages[MAX], n, capacity;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &capacity);

    FIFO(pages, n, capacity);
    LRU(pages, n, capacity);
    Optimal(pages, n, capacity);

    return 0;
}
