#include <stdio.h>
#include <stdlib.h>

int absint(int x) { return x < 0 ? -x : x; }

int fcfs(int req[], int n, int head)
{
    int dist = 0;
    for (int i = 0; i < n; i++)
    {
        dist += absint(req[i] - head);
        head = req[i];
    }
    return dist;
}
int sstf(int req[], int n, int head)
{
    int used[256] = {0}, dist = 0;
    for (int c = 0; c < n; c++)
    {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++)
            if (!used[i])
            {
                int d = absint(req[i] - head);
                if (d < best)
                {
                    best = d;
                    idx = i;
                }
            }
        used[idx] = 1;
        dist += absint(req[idx] - head);
        head = req[idx];
    }
    return dist;
}
int scan(int req[], int n, int head, int maxCyl)
{
    int dist = 0;
    int up[256], dn[256], u = 0, d = 0;
    for (int i = 0; i < n; i++)
    {
        if (req[i] >= head)
            up[u++] = req[i];
        else
            dn[d++] = req[i];
    }
    // sort up ascending, dn descending
    for (int i = 0; i < u - 1; i++)
        for (int j = i + 1; j < u; j++)
            if (up[j] < up[i])
            {
                int t = up[i];
                up[i] = up[j];
                up[j] = t;
            }
    for (int i = 0; i < d - 1; i++)
        for (int j = i + 1; j < d; j++)
            if (dn[j] > dn[i])
            {
                int t = dn[i];
                dn[i] = dn[j];
                dn[j] = t;
            }
    for (int i = 0; i < u; i++)
    {
        dist += absint(up[i] - head);
        head = up[i];
    }
    if (d > 0)
    {
        dist += absint(maxCyl - 1 - head);
        head = maxCyl - 1;
        for (int i = 0; i < d; i++)
        {
            dist += absint(head - dn[i]);
            head = dn[i];
        }
    }
    return dist;
}
int cscan(int req[], int n, int head, int maxCyl)
{
    int dist = 0;
    int up[256], dn[256], u = 0, d = 0;
    for (int i = 0; i < n; i++)
    {
        if (req[i] >= head)
            up[u++] = req[i];
        else
            dn[d++] = req[i];
    }
    for (int i = 0; i < u - 1; i++)
        for (int j = i + 1; j < u; j++)
            if (up[j] < up[i])
            {
                int t = up[i];
                up[i] = up[j];
                up[j] = t;
            }
    for (int i = 0; i < d - 1; i++)
        for (int j = i + 1; j < d; j++)
            if (dn[j] < dn[i])
            {
                int t = dn[i];
                dn[i] = dn[j];
                dn[j] = t;
            }
    for (int i = 0; i < u; i++)
    {
        dist += absint(up[i] - head);
        head = up[i];
    }
    if (d > 0)
    {
        dist += absint(maxCyl - 1 - head);
        head = 0;
        dist += maxCyl - 1;
        for (int i = 0; i < d; i++)
        {
            dist += absint(dn[i] - head);
            head = dn[i];
        }
    }
    return dist;
}

int main()
{
    int n, head, maxCyl;
    printf("Number of requests: ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;
    int req[256];
    printf("Enter requests: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &req[i]);
    printf("Initial head: ");
    scanf("%d", &head);
    printf("Max cylinders (e.g., 200): ");
    scanf("%d", &maxCyl);
    printf("\nFCFS total movement: %d\n", fcfs(req, n, head));
    printf("SSTF total movement: %d\n", sstf(req, n, head));
    printf("SCAN total movement: %d\n", scan(req, n, head, maxCyl));
    printf("C-SCAN total movement: %d\n", cscan(req, n, head, maxCyl));
    return 0;
}
