#include <stdio.h>

typedef struct
{
    int pid, arrival, burst, completion, waiting, turnaround;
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
        printf("P%d arrival burst: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
    }

    // sort by arrival time
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (p[j].arrival < p[i].arrival)
            {
                P t = p[i];
                p[i] = p[j];
                p[j] = t;
            }

    int time = 0;
    for (int i = 0; i < n; i++)
    {
        if (time < p[i].arrival)
            time = p[i].arrival;
        time += p[i].burst;
        p[i].completion = time;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    double avgW = 0, avgT = 0;
    printf("\nFCFS Scheduling\n");
    printf("PID\tAT\tBT\tCT\tWT\tTAT\n");
    for (int i = 0; i < n; i++)
    {
        avgW += p[i].waiting;
        avgT += p[i].turnaround;
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst,
               p[i].completion, p[i].waiting, p[i].turnaround);
    }
    printf("\nAverage Waiting Time: %.2f\nAverage Turnaround Time: %.2f\n", avgW / n, avgT / n);
    return 0;
}
