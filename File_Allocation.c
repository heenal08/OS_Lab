
#include <stdio.h>

void sequential()
{
    int start, length;

    printf("\n--- Sequential File Allocation ---\n");

    printf("Enter starting block: ");
    scanf("%d", &start);

    printf("Enter length of file: ");
    scanf("%d", &length);

    printf("Allocated Blocks:\n");

    for (int i = 0; i < length; i++)
    {
        printf("%d -> ", start + i);
    }

    printf("NULL\n");
}

void indexed()
{
    int n, indexBlock;

    printf("\n--- Indexed File Allocation ---\n");

    printf("Enter index block: ");
    scanf("%d", &indexBlock);

    printf("Enter number of file blocks: ");
    scanf("%d", &n);

    int blocks[n];

    printf("Enter file block numbers:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &blocks[i]);
    }

    printf("\nIndex Block: %d\n", indexBlock);

    printf("Allocated Blocks: ");

    for (int i = 0; i < n; i++)
    {
        printf("%d ", blocks[i]);
    }

    printf("\n");
}

void linked()
{
    int n;

    printf("\n--- Linked File Allocation ---\n");

    printf("Enter number of blocks: ");
    scanf("%d", &n);

    int blocks[n];

    printf("Enter block numbers:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &blocks[i]);
    }

    printf("\nLinked Allocation:\n");

    for (int i = 0; i < n - 1; i++)
    {
        printf("%d -> ", blocks[i]);
    }

    printf("%d -> NULL\n", blocks[n - 1]);
}

int main()
{
    int choice;

    do
    {
        printf("\n========== File Allocation Strategies ==========\n");
        printf("1. Sequential Allocation\n");
        printf("2. Indexed Allocation\n");
        printf("3. Linked Allocation\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                sequential();
                break;

            case 2:
                indexed();
                break;

            case 3:
                linked();
                break;

            case 4:
                printf("Exiting Program...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 4);

    return 0;
}
