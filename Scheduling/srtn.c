#include <stdio.h>
#include <limits.h>

int main()
{
    int n, i;
    int at[20], bt[20], rt[20], ct[20], wt[20], tat[20];
    int completed = 0, time = 0, shortest;
    int min_rt;
    float avg_wt = 0, avg_tat = 0;

    printf("SRTN Scheduling\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter arrival time and burst time for P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    printf("\nExecution Order:\n");

    while (completed < n)
    {
        shortest = -1;
        min_rt = INT_MAX;

        for (i = 0; i < n; i++)
        {
            if (at[i] <= time && rt[i] > 0 && rt[i] < min_rt)
            {
                min_rt = rt[i];
                shortest = i;
            }
        }

        if (shortest == -1)
        {
            printf("Time %d-%d: CPU Idle\n", time, time + 1);
            time++;
            continue;
        }

        printf("Time %d-%d: P%d\n", time, time + 1, shortest + 1);

        rt[shortest]--;
        time++;

        if (rt[shortest] == 0)
        {
            completed++;
            ct[shortest] = time;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];
        }
    }

    printf("\nProcess\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++)
    {
        avg_wt += wt[i];
        avg_tat += tat[i];

        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time: %.2f", avg_wt / n);
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat / n);

    return 0;
}