#include <stdio.h>

int main()
{
    int n, i, test;
    int bt[20], rt[20], ct[20], wt[20], tat[20];
    int q1, q2, q;
    int time, completed;
    float avg_wt, avg_tat;
    float avg_wt_result[2], avg_tat_result[2];

    printf("Round Robin Scheduling\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter burst time for P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    printf("Enter first time quantum: ");
    scanf("%d", &q1);

    printf("Enter second time quantum: ");
    scanf("%d", &q2);

    for (test = 0; test < 2; test++)
    {
        if (test == 0)
            q = q1;
        else
            q = q2;

        time = 0;
        completed = 0;
        avg_wt = 0;
        avg_tat = 0;

        for (i = 0; i < n; i++)
        {
            rt[i] = bt[i];
            ct[i] = 0;
            wt[i] = 0;
            tat[i] = 0;
        }

        printf("\n\nRound Robin Scheduling with Time Quantum = %d\n", q);
        printf("Execution Order:\n");

        while (completed < n)
        {
            for (i = 0; i < n; i++)
            {
                if (rt[i] > 0)
                {
                    if (rt[i] > q)
                    {
                        printf("P%d (%d-%d)\n", i + 1, time, time + q);
                        time = time + q;
                        rt[i] = rt[i] - q;
                    }
                    else
                    {
                        printf("P%d (%d-%d)\n", i + 1, time, time + rt[i]);
                        time = time + rt[i];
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
            avg_wt = avg_wt + wt[i];
            avg_tat = avg_tat + tat[i];

            printf("P%d\t%d\t%d\t\t%d\t%d\n",
                   i + 1, bt[i], ct[i], wt[i], tat[i]);
        }

        avg_wt = avg_wt / n;
        avg_tat = avg_tat / n;

        avg_wt_result[test] = avg_wt;
        avg_tat_result[test] = avg_tat;

        printf("\nAverage Waiting Time: %.2f", avg_wt);
        printf("\nAverage Turnaround Time: %.2f\n", avg_tat);
    }

    printf("\n\nComparison\n");
    printf("Time Quantum %d: Average Waiting Time = %.2f\n", q1, avg_wt_result[0]);
    printf("Time Quantum %d: Average Waiting Time = %.2f\n", q2, avg_wt_result[1]);

    if (avg_wt_result[0] < avg_wt_result[1])
    {
        printf("Time Quantum %d gives better average waiting time.\n", q1);
    }
    else if (avg_wt_result[1] < avg_wt_result[0])
    {
        printf("Time Quantum %d gives better average waiting time.\n", q2);
    }
    else
    {
        printf("Both time quantum values give same average waiting time.\n");
    }

    return 0;
}