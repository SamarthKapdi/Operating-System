#include <stdio.h>

// Simplified 2-level MLFQ: Q1 RR (quantum=2), Q2 FCFS
typedef struct
{
    int pid, arrival, burst, remaining, completion;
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
        printf("P%d arrival burst: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].completion = 0;
    }
    int time = 0, completed = 0;
    const int q1 = 2;
    while (completed < n)
    {
        int progressed = 0;
        // Q1 round robin among processes with remaining>0 and remaining> (burst/2) to emulate demotion
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].remaining > p[i].burst / 2)
            {
                int exec = p[i].remaining < q1 ? p[i].remaining : q1;
                p[i].remaining -= exec;
                time += exec;
                progressed = 1;
                if (p[i].remaining == 0)
                {
                    p[i].completion = time;
                    completed++;
                }
            }
        }
        // Q2 FCFS for demoted processes
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].remaining <= p[i].burst / 2)
            {
                time += p[i].remaining;
                p[i].remaining = 0;
                progressed = 1;
                p[i].completion = time;
                completed++;
            }
        }
        if (!progressed)
        {
            int na = 1e9;
            for (int i = 0; i < n; i++)
                if (p[i].remaining > 0 && p[i].arrival > time && p[i].arrival < na)
                    na = p[i].arrival;
            if (na == 1e9)
                break;
            time = na;
        }
    }
    double avgW = 0, avgT = 0;
    printf("\nMLFQ (Q1 RR q=2, Q2 FCFS)\n");
    printf("PID\tAT\tBT\tCT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
    {
        int tat = p[i].completion - p[i].arrival;
        int wt = tat - p[i].burst;
        avgW += wt;
        avgT += tat;
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst, p[i].completion, wt, tat);
    }
    printf("\nAverage WT: %.2f\nAverage TAT: %.2f\n", avgW / n, avgT / n);
    return 0;
}
