#include <stdio.h>

int main()
{
    int n;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int bt[n], pr[n], wt[n], tat[n], pid[n];

    // Input Burst Time and Priority
    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        printf("\nEnter Burst Time for Process P%d: ", i + 1);
        scanf("%d", &bt[i]);

        printf("Enter Priority for Process P%d: ", i + 1);
        scanf("%d", &pr[i]);
    }

    // Sort according to Priority
    // Smaller number = Higher priority
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (pr[i] > pr[j])
            {
                // Swap Priority
                int temp = pr[i];
                pr[i] = pr[j];
                pr[j] = temp;

                // Swap Burst Time
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                // Swap Process ID
                temp = pid[i];
                pid[i] = pid[j];
                pid[j] = temp;
            }
        }
    }

    // Waiting Time Calculation
    wt[0] = 0;

    for (int i = 1; i < n; i++)
    {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    // Turnaround Time Calculation
    int total_wt = 0, total_tat = 0;

    for (int i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];

        total_wt += wt[i];
        total_tat += tat[i];
    }

    // Display Result
    printf("\nProcess\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");

    for (int i = 0; i < n; i++)
    {
        printf("P%d\t%d\t\t%d\t\t%d\t\t%d\n",
               pid[i],
               pr[i],
               bt[i],
               wt[i],
               tat[i]);
    }

    // Average Times
    printf("\nAverage Waiting Time = %.2f",
           (float)total_wt / n);

    printf("\nAverage Turnaround Time = %.2f\n",
           (float)total_tat / n);

    return 0;
}
