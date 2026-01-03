#include <cstdio>

struct P
{
    int pid, arrival, burst, priority, completion, waiting, turnaround, done;
};

int main()
{
    int n;
    std::printf("Enter number of processes: ");
    if (std::scanf("%d", &n) != 1 || n <= 0)
        return 0;
    if (n > 200)
        n = 200;
    P p[200];
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        p[i].done = 0;
        std::printf("P%d arrival burst priority: ", i + 1);
        std::scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
    }
    int time = 0, completed = 0;
    while (completed < n)
    {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++)
            if (!p[i].done && p[i].arrival <= time && p[i].priority < best)
            {
                best = p[i].priority;
                idx = i;
            }
        if (idx == -1)
        {
            int na = 1e9;
            for (int i = 0; i < n; i++)
                if (!p[i].done && p[i].arrival < na)
                    na = p[i].arrival;
            time = na;
            continue;
        }
        time += p[idx].burst;
        p[idx].completion = time;
        p[idx].turnaround = time - p[idx].arrival;
        p[idx].waiting = p[idx].turnaround - p[idx].burst;
        p[idx].done = 1;
        completed++;
    }
    double avgW = 0, avgT = 0;
    std::printf("\nPriority (Non-preemptive)\n");
    std::printf("PID\tAT\tBT\tPR\tCT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
    {
        avgW += p[i].waiting;
        avgT += p[i].turnaround;
        std::printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst, p[i].priority, p[i].completion, p[i].waiting, p[i].turnaround);
    }
    std::printf("\nAverage WT: %.2f\nAverage TAT: %.2f\n", avgW / n, avgT / n);
    return 0;
}
