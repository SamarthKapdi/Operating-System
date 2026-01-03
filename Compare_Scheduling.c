#include <stdio.h>

typedef struct
{
    int pid, arrival, burst, priority;
} P;

void fcfs(const P *in, int n, double *avgW, double *avgT)
{
    int time = 0;
    double W = 0, T = 0;
    P p[128];
    for (int i = 0; i < n; i++)
        p[i] = in[i];
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (p[j].arrival < p[i].arrival)
            {
                P t = p[i];
                p[i] = p[j];
                p[j] = t;
            }
    for (int i = 0; i < n; i++)
    {
        if (time < p[i].arrival)
            time = p[i].arrival;
        time += p[i].burst;
        T += time - p[i].arrival;
        W += (time - p[i].arrival - p[i].burst);
    }
    *avgW = W / n;
    *avgT = T / n;
}

void sjf(const P *in, int n, double *avgW, double *avgT)
{
    int time = 0, done[128] = {0}, completed = 0;
    double W = 0, T = 0;
    P p[128];
    for (int i = 0; i < n; i++)
        p[i] = in[i];
    while (completed < n)
    {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++)
            if (!done[i] && p[i].arrival <= time && p[i].burst < best)
            {
                best = p[i].burst;
                idx = i;
            }
        if (idx == -1)
        {
            int na = 1e9;
            for (int i = 0; i < n; i++)
                if (!done[i] && p[i].arrival < na)
                    na = p[i].arrival;
            time = na;
            continue;
        }
        time += p[idx].burst;
        T += time - p[idx].arrival;
        W += (time - p[idx].arrival - p[idx].burst);
        done[idx] = 1;
        completed++;
    }
    *avgW = W / n;
    *avgT = T / n;
}

void priority_np(const P *in, int n, double *avgW, double *avgT)
{
    int time = 0, done[128] = {0}, completed = 0;
    double W = 0, T = 0;
    P p[128];
    for (int i = 0; i < n; i++)
        p[i] = in[i];
    while (completed < n)
    {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++)
            if (!done[i] && p[i].arrival <= time && p[i].priority < best)
            {
                best = p[i].priority;
                idx = i;
            }
        if (idx == -1)
        {
            int na = 1e9;
            for (int i = 0; i < n; i++)
                if (!done[i] && p[i].arrival < na)
                    na = p[i].arrival;
            time = na;
            continue;
        }
        time += p[idx].burst;
        T += time - p[idx].arrival;
        W += (time - p[idx].arrival - p[idx].burst);
        done[idx] = 1;
        completed++;
    }
    *avgW = W / n;
    *avgT = T / n;
}

void rr(const P *in, int n, int q, double *avgW, double *avgT)
{
    int time = 0, rem[128], comp[128] = {0};
    double W = 0, T = 0;
    P p[128];
    for (int i = 0; i < n; i++)
    {
        p[i] = in[i];
        rem[i] = p[i].burst;
    }
    int completed = 0;
    int changed;
    while (completed < n)
    {
        changed = 0;
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= time && rem[i] > 0)
            {
                int exec = rem[i] < q ? rem[i] : q;
                time += exec;
                rem[i] -= exec;
                changed = 1;
                if (rem[i] == 0)
                {
                    comp[i] = time;
                    completed++;
                }
            }
        }
        if (!changed)
        {
            int na = 1e9;
            for (int i = 0; i < n; i++)
                if (rem[i] > 0 && p[i].arrival > time && p[i].arrival < na)
                    na = p[i].arrival;
            if (na == 1e9)
                break;
            time = na;
        }
    }
    for (int i = 0; i < n; i++)
    {
        int tat = comp[i] - p[i].arrival;
        int wt = tat - p[i].burst;
        T += tat;
        W += wt;
    }
    *avgW = W / n;
    *avgT = T / n;
}

int main()
{
    int n;
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;
    if (n > 128)
        n = 128;
    P p[128];
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        printf("P%d arrival burst priority: ", i + 1);
        scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
    }
    int q;
    printf("Enter RR quantum: ");
    if (scanf("%d", &q) != 1 || q <= 0)
        q = 2;
    double w, t;
    fcfs(p, n, &w, &t);
    printf("\nFCFS -> Avg WT: %.2f, Avg TAT: %.2f\n", w, t);
    sjf(p, n, &w, &t);
    printf("SJF  -> Avg WT: %.2f, Avg TAT: %.2f\n", w, t);
    priority_np(p, n, &w, &t);
    printf("PRIO -> Avg WT: %.2f, Avg TAT: %.2f\n", w, t);
    rr(p, n, q, &w, &t);
    printf("RR(q=%d) -> Avg WT: %.2f, Avg TAT: %.2f\n", q, w, t);
    return 0;
}
