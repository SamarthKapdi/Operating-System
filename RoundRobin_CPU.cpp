#include <cstdio>

struct Process
{
    int pid, arrival, burst, remaining, completion, waiting, turnaround;
};

int main()
{
    int n, q;
    std::printf("Enter number of processes: ");
    if (std::scanf("%d", &n) != 1 || n <= 0)
        return 0;
    std::printf("Enter time quantum: ");
    if (std::scanf("%d", &q) != 1 || q <= 0)
        return 0;
    if (n > 200)
        n = 200;
    Process p[200];
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        std::printf("P%d arrival burst: ", i + 1);
        std::scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].completion = p[i].waiting = p[i].turnaround = 0;
    }
    int time = 0, completed = 0;
    bool changed;
    while (completed < n)
    {
        changed = false;
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= time && p[i].remaining > 0)
            {
                int exec = p[i].remaining < q ? p[i].remaining : q;
                time += exec;
                p[i].remaining -= exec;
                changed = true;
                if (p[i].remaining == 0)
                {
                    p[i].completion = time;
                    completed++;
                }
            }
        }
        if (!changed)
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
    std::printf("\nRound Robin (q=%d)\n", q);
    std::printf("PID\tAT\tBT\tCT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
    {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        avgW += p[i].waiting;
        avgT += p[i].turnaround;
        std::printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst, p[i].completion, p[i].waiting, p[i].turnaround);
    }
    std::printf("\nAverage WT: %.2f\nAverage TAT: %.2f\n", avgW / n, avgT / n);
    return 0;
}
