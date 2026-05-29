#include <stdio.h>

struct Process
{
    int pid;
    int burst;
    int type; // 1 = System, 2 = User
    int waiting;
    int turnaround;
};

int main()
{
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    // Input process details
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        printf("\nEnter Burst Time for P%d: ", i + 1);
        scanf("%d", &p[i].burst);

        printf("Enter Process Type (1-System, 2-User): ");
        scanf("%d", &p[i].type);
    }

    int time = 0;

    printf("\nExecution Order:\n");

    // Execute System Processes first (FCFS)
    for (int i = 0; i < n; i++)
    {
        if (p[i].type == 1)
        {
            p[i].waiting = time;
            time += p[i].burst;
            p[i].turnaround = time;

            printf("P%d (System)\n", p[i].pid);
        }
    }

    // Execute User Processes next (FCFS)
    for (int i = 0; i < n; i++)
    {
        if (p[i].type == 2)
        {
            p[i].waiting = time;
            time += p[i].burst;
            p[i].turnaround = time;

            printf("P%d (User)\n", p[i].pid);
        }
    }

    // Display process details
    printf("\nProcess\tType\tBurst\tWaiting\tTurnaround\n");

    for (int i = 0; i < n; i++)
    {
        printf("P%d\t", p[i].pid);

        if (p[i].type == 1)
            printf("System\t");
        else
            printf("User\t");

        printf("%d\t%d\t%d\n",
               p[i].burst,
               p[i].waiting,
               p[i].turnaround);
    }

    return 0;
}
