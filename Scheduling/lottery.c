#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int n, i, q;
    int bt[20], rt[20], tickets[20];
    int ct[20], wt[20], tat[20];
    int completed = 0, time_now = 0;
    int total_tickets, winning_ticket, sum, selected;
    int run_time;
    float avg_wt = 0, avg_tat = 0;

    srand((unsigned int)time(NULL));

    printf("Lottery Scheduling\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter burst time and tickets for P%d: ", i + 1);
        scanf("%d %d", &bt[i], &tickets[i]);
        rt[i] = bt[i];
    }

    printf("Enter time quantum: ");
    scanf("%d", &q);

    printf("\nExecution Log:\n");

    while (completed < n)
    {
        total_tickets = 0;

        for (i = 0; i < n; i++)
        {
            if (rt[i] > 0)
            {
                total_tickets += tickets[i];
            }
        }

        winning_ticket = (rand() % total_tickets) + 1;

        sum = 0;
        selected = -1;

        for (i = 0; i < n; i++)
        {
            if (rt[i] > 0)
            {
                sum += tickets[i];

                if (winning_ticket <= sum)
                {
                    selected = i;
                    break;
                }
            }
        }

        if (rt[selected] > q)
        {
            run_time = q;
        }
        else
        {
            run_time = rt[selected];
        }

        printf("Ticket %d selected: P%d runs from %d to %d\n",
               winning_ticket, selected + 1, time_now, time_now + run_time);

        time_now += run_time;
        rt[selected] -= run_time;

        if (rt[selected] == 0)
        {
            ct[selected] = time_now;
            completed++;
        }
    }

    for (i = 0; i < n; i++)
    {
        tat[i] = ct[i];
        wt[i] = tat[i] - bt[i];
    }

    printf("\nProcess\tBurst\tTickets\tCompletion\tWaiting\tTurnaround\n");

    for (i = 0; i < n; i++)
    {
        avg_wt += wt[i];
        avg_tat += tat[i];

        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               i + 1, bt[i], tickets[i], ct[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time: %.2f", avg_wt / n);
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat / n);

    return 0;
}