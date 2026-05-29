
#include <stdio.h>

void singleLevel()
{
    int n;
    char files[20][20];

    printf("\n--- Single Level Directory ---\n");

    printf("Enter number of files: ");
    scanf("%d", &n);

    printf("Enter file names:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%s", files[i]);
    }

    printf("\nFiles in Single Level Directory:\n");

    for (int i = 0; i < n; i++)
    {
        printf("%s\n", files[i]);
    }
}

void twoLevel()
{
    int users, files;

    printf("\n--- Two Level Directory ---\n");

    printf("Enter number of users: ");
    scanf("%d", &users);

    for (int i = 0; i < users; i++)
    {
        char username[20];
        char filename[20][20];

        printf("\nEnter user name: ");
        scanf("%s", username);

        printf("Enter number of files for %s: ", username);
        scanf("%d", &files);

        printf("Enter file names:\n");

        for (int j = 0; j < files; j++)
        {
            scanf("%s", filename[j]);
        }

        printf("\nUser: %s\n", username);

        for (int j = 0; j < files; j++)
        {
            printf("%s\n", filename[j]);
        }
    }
}

void hierarchical()
{
    int dirs, files;

    printf("\n--- Hierarchical Directory ---\n");

    printf("Enter number of directories: ");
    scanf("%d", &dirs);

    for (int i = 0; i < dirs; i++)
    {
        char dirname[20];
        char filename[20][20];

        printf("\nEnter directory name: ");
        scanf("%s", dirname);

        printf("Enter number of files in %s: ", dirname);
        scanf("%d", &files);

        printf("Enter file names:\n");

        for (int j = 0; j < files; j++)
        {
            scanf("%s", filename[j]);
        }

        printf("\nDirectory: %s\n", dirname);

        for (int j = 0; j < files; j++)
        {
            printf("  %s\n", filename[j]);
        }
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n========== File Organization Techniques ==========\n");
        printf("1. Single Level Directory\n");
        printf("2. Two Level Directory\n");
        printf("3. Hierarchical Directory\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                singleLevel();
                break;

            case 2:
                twoLevel();
                break;

            case 3:
                hierarchical();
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
