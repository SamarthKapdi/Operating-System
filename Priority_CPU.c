#include <stdio.h>

typedef struct
{
    int pid, arrival, burst, priority, completion, waiting, turnaround, done;
} P;

int main()
{
    int n;
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;
    P p[100];
    if (n > 100)
        n = 100;
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        p[i].done = 0;
        printf("P%d arrival burst priority: ", i + 1);
        scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
    }

    int time = 0, completed = 0;
    while (completed < n)
    {
        int idx = -1, bestPr = 1e9;
        for (int i = 0; i < n; i++)
        {
            if (!p[i].done && p[i].arrival <= time && p[i].priority < bestPr)
            {
                bestPr = p[i].priority;
                idx = i;
            }
        }
        if (idx == -1)
        {
            int nextArrival = 1e9;
            for (int i = 0; i < n; i++)
                if (!p[i].done && p[i].arrival < nextArrival)
                    nextArrival = p[i].arrival;
            time = nextArrival;
            continue;
        }
        time += p[idx].burst;
        p[idx].completion = time;
        p[idx].turnaround = p[idx].completion - p[idx].arrival;
        p[idx].waiting = p[idx].turnaround - p[idx].burst;
        p[idx].done = 1;
        completed++;
    }

    double avgW = 0, avgT = 0;
    printf("\nPriority (Non-preemptive) Scheduling\n");
    printf("PID\tAT\tBT\tPR\tCT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
    {
        avgW += p[i].waiting;
        avgT += p[i].turnaround;
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst, p[i].priority,
               p[i].completion, p[i].waiting, p[i].turnaround);
    }
    printf("\nAverage Waiting Time: %.2f\nAverage Turnaround Time: %.2f\n", avgW / n, avgT / n);
    return 0;
}
