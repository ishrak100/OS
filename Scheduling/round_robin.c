#include <stdio.h>

int main()
{
    int n, i, q;
    int bt[20], rt[20], ct[20], wt[20], tat[20];
    int time = 0, completed = 0;
    float avg_wt = 0, avg_tat = 0;

    printf("Round Robin Scheduling\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter burst time for P%d: ", i + 1);
        scanf("%d", &bt[i]);
        rt[i] = bt[i];
    }

    printf("Enter time quantum: ");
    scanf("%d", &q);

    printf("\nExecution Order:\n");

    while (completed < n)
    {
        for (i = 0; i < n; i++)
        {
            if (rt[i] > 0)
            {
                if (rt[i] > q)
                {
                    printf("P%d (%d-%d)\n", i + 1, time, time + q);
                    time += q;
                    rt[i] -= q;
                }
                else
                {
                    printf("P%d (%d-%d)\n", i + 1, time, time + rt[i]);
                    time += rt[i];
                    rt[i] = 0;
                    ct[i] = time;
                    completed++;
                }
            }
        }
    }

    for (i = 0; i < n; i++)
    {
        tat[i] = ct[i];
        wt[i] = tat[i] - bt[i];
    }

    printf("\nProcess\tBurst\tCompletion\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++)
    {
        avg_wt += wt[i];
        avg_tat += tat[i];

        printf("P%d\t%d\t%d\t\t%d\t%d\n",
               i + 1, bt[i], ct[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time: %.2f", avg_wt / n);
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat / n);

    return 0;
}