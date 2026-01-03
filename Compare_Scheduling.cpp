#include <cstdio>

struct P
{
    int pid, arrival, burst, priority;
};

void fcfs(P p[], int n, double *w, double *t)
{
    int time = 0;
    double W = 0, T = 0;
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (p[j].arrival < p[i].arrival)
            {
                P x = p[i];
                p[i] = p[j];
                p[j] = x;
            }
    for (int i = 0; i < n; i++)
    {
        if (time < p[i].arrival)
            time = p[i].arrival;
        time += p[i].burst;
        T += time - p[i].arrival;
        W += time - p[i].arrival - p[i].burst;
    }
    *w = W / n;
    *t = T / n;
}
void sjf(P p[], int n, double *w, double *t)
{
    int time = 0, done[256] = {0}, completed = 0;
    double W = 0, T = 0;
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
        W += time - p[idx].arrival - p[idx].burst;
        done[idx] = 1;
        completed++;
    }
    *w = W / n;
    *t = T / n;
}
void prio(P p[], int n, double *w, double *t)
{
    int time = 0, done[256] = {0}, completed = 0;
    double W = 0, T = 0;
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
        W += time - p[idx].arrival - p[idx].burst;
        done[idx] = 1;
        completed++;
    }
    *w = W / n;
    *t = T / n;
}
void rr(P p[], int n, int q, double *w, double *t)
{
    int time = 0, rem[256], comp[256];
    for (int i = 0; i < n; i++)
    {
        rem[i] = p[i].burst;
        comp[i] = 0;
    }
    int completed = 0;
    bool changed;
    double W = 0, T = 0;
    while (completed < n)
    {
        changed = false;
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrival <= time && rem[i] > 0)
            {
                int exec = rem[i] < q ? rem[i] : q;
                time += exec;
                rem[i] -= exec;
                changed = true;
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
    *w = W / n;
    *t = T / n;
}

int main()
{
    int n;
    std::printf("Enter number of processes: ");
    if (std::scanf("%d", &n) != 1 || n <= 0)
        return 0;
    if (n > 256)
        n = 256;
    P p[256];
    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;
        std::printf("P%d arrival burst priority: ", i + 1);
        std::scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
    }
    int q;
    std::printf("Enter RR quantum: ");
    if (std::scanf("%d", &q) != 1 || q <= 0)
        q = 2;
    double w, t;
    fcfs(p, n, &w, &t);
    std::printf("\nFCFS -> Avg WT: %.2f, Avg TAT: %.2f\n", w, t);
    sjf(p, n, &w, &t);
    std::printf("SJF  -> Avg WT: %.2f, Avg TAT: %.2f\n", w, t);
    prio(p, n, &w, &t);
    std::printf("PRIO -> Avg WT: %.2f, Avg TAT: %.2f\n", w, t);
    rr(p, n, q, &w, &t);
    std::printf("RR(q=%d) -> Avg WT: %.2f, Avg TAT: %.2f\n", q, w, t);
    return 0;
}
