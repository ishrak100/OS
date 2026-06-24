#include <stdio.h>

int main()
{
    int n, i, j;
    int bt[20], bt_sjf[20];
    int wt_fcfs[20], tat_fcfs[20];
    int wt_sjf[20], tat_sjf[20], pid[20];
    int temp;
    float avg_wt_fcfs = 0, avg_tat_fcfs = 0;
    float avg_wt_sjf = 0, avg_tat_sjf = 0;

    printf("FCFS and SJF Scheduling Comparison\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter burst time for P%d: ", i + 1);
        scanf("%d", &bt[i]);

        bt_sjf[i] = bt[i];
        pid[i] = i + 1;
    }

    /* FCFS Calculation */
    wt_fcfs[0] = 0;
    tat_fcfs[0] = bt[0];

    for (i = 1; i < n; i++)
    {
        wt_fcfs[i] = wt_fcfs[i - 1] + bt[i - 1];
        tat_fcfs[i] = wt_fcfs[i] + bt[i];
    }

    printf("\nFCFS Scheduling\n");
    printf("Gantt Chart:\n");
    for (i = 0; i < n; i++)
    {
        printf("| P%d ", i + 1);
    }
    printf("|\n");

    printf("0");
    for (i = 0; i < n; i++)
    {
        printf("   %d", tat_fcfs[i]);
    }

    printf("\n\nProcess\tBurst\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++)
    {
        avg_wt_fcfs += wt_fcfs[i];
        avg_tat_fcfs += tat_fcfs[i];

        printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt_fcfs[i], tat_fcfs[i]);
    }

    avg_wt_fcfs = avg_wt_fcfs / n;
    avg_tat_fcfs = avg_tat_fcfs / n;

    printf("\nAverage Waiting Time in FCFS: %.2f", avg_wt_fcfs);
    printf("\nAverage Turnaround Time in FCFS: %.2f\n", avg_tat_fcfs);

    /* SJF Sorting using simple selection-sort style */
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (bt_sjf[i] > bt_sjf[j])
            {
                temp = bt_sjf[i];
                bt_sjf[i] = bt_sjf[j];
                bt_sjf[j] = temp;

                temp = pid[i];
                pid[i] = pid[j];
                pid[j] = temp;
            }
        }
    }

    /* SJF Calculation */
    wt_sjf[0] = 0;
    tat_sjf[0] = bt_sjf[0];

    for (i = 1; i < n; i++)
    {
        wt_sjf[i] = wt_sjf[i - 1] + bt_sjf[i - 1];
        tat_sjf[i] = wt_sjf[i] + bt_sjf[i];
    }

    printf("\n\nSJF Scheduling\n");
    printf("Gantt Chart:\n");
    for (i = 0; i < n; i++)
    {
        printf("| P%d ", pid[i]);
    }
    printf("|\n");

    printf("0");
    for (i = 0; i < n; i++)
    {
        printf("   %d", tat_sjf[i]);
    }

    printf("\n\nProcess\tBurst\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++)
    {
        avg_wt_sjf += wt_sjf[i];
        avg_tat_sjf += tat_sjf[i];

        printf("P%d\t%d\t%d\t%d\n", pid[i], bt_sjf[i], wt_sjf[i], tat_sjf[i]);
    }

    avg_wt_sjf = avg_wt_sjf / n;
    avg_tat_sjf = avg_tat_sjf / n;

    printf("\nAverage Waiting Time in SJF: %.2f", avg_wt_sjf);
    printf("\nAverage Turnaround Time in SJF: %.2f\n", avg_tat_sjf);

    printf("\n\nComparison\n");
    printf("FCFS Average Waiting Time = %.2f\n", avg_wt_fcfs);
    printf("SJF Average Waiting Time  = %.2f\n", avg_wt_sjf);

    if (avg_wt_fcfs > avg_wt_sjf)
    {
        printf("SJF gives less average waiting time than FCFS.\n");
        printf("Difference = %.2f\n", avg_wt_fcfs - avg_wt_sjf);
    }
    else if (avg_wt_fcfs < avg_wt_sjf)
    {
        printf("FCFS gives less average waiting time than SJF.\n");
        printf("Difference = %.2f\n", avg_wt_sjf - avg_wt_fcfs);
    }
    else
    {
        printf("Both FCFS and SJF have the same average waiting time.\n");
    }

    return 0;
}