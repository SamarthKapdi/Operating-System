#include <stdio.h>

typedef struct
{
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
    int turnaround;
} Process;

int main()
{
    int n, quantum;
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;
    printf("Enter time quantum: ");
    if (scanf("%d", &quantum) != 1 || quantum <= 0)
        return 0;

    Process p[100];
    if (n > 100)
        n = 100;
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        printf("P%d arrival burst: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].completion = p[i].waiting = p[i].turnaround = 0;
    }

    int time = 0;
    int completed = 0;
    int lastCompleted = -1;
    int changed;
    while (completed < n)
    {
        changed = 0;
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= time && p[i].remaining > 0)
            {
                int exec = p[i].remaining < quantum ? p[i].remaining : quantum;
                time += exec;
                p[i].remaining -= exec;
                changed = 1;
                if (p[i].remaining == 0)
                {
                    p[i].completion = time;
                    completed++;
                    lastCompleted = i;
                }
            }
        }
        if (!changed)
        {
            // advance time to next arrival
            int nextArrival = 1e9;
            for (int i = 0; i < n; i++)
                if (p[i].remaining > 0 && p[i].arrival > time)
                    if (p[i].arrival < nextArrival)
                        nextArrival = p[i].arrival;
            if (nextArrival == (int)1e9)
                break; // should not happen
            time = nextArrival;
        }
    }

    double avgW = 0, avgT = 0;
    printf("\nRound Robin Scheduling (quantum=%d)\n", quantum);
    printf("PID\tAT\tBT\tCT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
    {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        avgW += p[i].waiting;
        avgT += p[i].turnaround;
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst,
               p[i].completion, p[i].waiting, p[i].turnaround);
    }
    avgW /= n;
    avgT /= n;
    printf("\nAverage Waiting Time: %.2f\n", avgW);
    printf("Average Turnaround Time: %.2f\n", avgT);
    return 0;
}
