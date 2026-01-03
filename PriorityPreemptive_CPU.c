#include <stdio.h>

typedef struct
{
    int pid, arrival, burst, remaining, priority, completion, waiting, turnaround;
} P;

int main()
{
    int n;
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;
    if (n > 200)
        n = 200;
    P p[200];
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        printf("P%d arrival burst priority: ", i + 1);
        scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
        p[i].remaining = p[i].burst;
        p[i].completion = 0;
    }
    int time = 0, completed = 0;
    while (completed < n)
    {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++)
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].priority < best)
            {
                best = p[i].priority;
                idx = i;
            }
        if (idx == -1)
        {
            int na = 1e9;
            for (int i = 0; i < n; i++)
                if (p[i].remaining > 0 && p[i].arrival < na)
                    na = p[i].arrival;
            time = na;
            continue;
        }
        p[idx].remaining--;
        time++;
        if (p[idx].remaining == 0)
        {
            p[idx].completion = time;
            completed++;
        }
    }
    double avgW = 0, avgT = 0;
    printf("\nPriority (Preemptive)\n");
    printf("PID\tAT\tBT\tPR\tCT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
    {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        avgW += p[i].waiting;
        avgT += p[i].turnaround;
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst, p[i].priority, p[i].completion, p[i].waiting, p[i].turnaround);
    }
    printf("\nAverage WT: %.2f\nAverage TAT: %.2f\n", avgW / n, avgT / n);
    return 0;
}
