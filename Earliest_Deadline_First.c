#include <stdio.h>

struct Process
{
    int pid;
    int burst;
    int period;
    int remaining;
    int deadline;
};

int main()
{
    int n, time, hyper = 1;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    // Input process details
    for (int i = 0; i < n; i++)
    {
        printf("\nEnter Burst Time and Period for Process P%d: ", i + 1);
        scanf("%d %d", &p[i].burst, &p[i].period);

        p[i].pid = i + 1;
        p[i].remaining = p[i].burst;
        p[i].deadline = p[i].period;

        // Hyperperiod calculation
        hyper *= p[i].period;
    }

    printf("\nEarliest Deadline First Scheduling:\n");
    printf("Time\tProcess\n");

    // EDF Scheduling
    for (time = 0; time < hyper; time++)
    {
        int earliest = -1;

        // Reset process at start of new period
        for (int i = 0; i < n; i++)
        {
            if (time % p[i].period == 0)
            {
                p[i].remaining = p[i].burst;
                p[i].deadline = time + p[i].period;
            }
        }

        // Select process with earliest deadline
        for (int i = 0; i < n; i++)
        {
            if (p[i].remaining > 0)
            {
                if (earliest == -1 ||
                    p[i].deadline < p[earliest].deadline)
                {
                    earliest = i;
                }
            }
        }

        // Execute selected process
        if (earliest != -1)
        {
            printf("%d\tP%d\n", time, p[earliest].pid);
            p[earliest].remaining--;
        }
        else
        {
            printf("%d\tIDLE\n", time);
        }
    }

    return 0;
}
