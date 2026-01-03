#include <stdio.h>

int fifo(int frames, int ref[], int n)
{
    int f[32];
    for (int i = 0; i < frames; i++)
        f[i] = -1;
    int next = 0, faults = 0;
    for (int i = 0; i < n; i++)
    {
        int hit = 0;
        for (int j = 0; j < frames; j++)
            if (f[j] == ref[i])
            {
                hit = 1;
                break;
            }
        if (!hit)
        {
            f[next] = ref[i];
            next = (next + 1) % frames;
            faults++;
        }
    }
    return faults;
}

int lru(int frames, int ref[], int n)
{
    int f[32], last[32];
    for (int i = 0; i < frames; i++)
    {
        f[i] = -1;
        last[i] = -1;
    }
    int faults = 0;
    for (int i = 0; i < n; i++)
    {
        int page = ref[i], hit = -1;
        for (int j = 0; j < frames; j++)
            if (f[j] == page)
            {
                hit = j;
                break;
            }
        if (hit != -1)
        {
            last[hit] = i;
            continue;
        }
        int victim = -1, minLast = 1e9;
        for (int j = 0; j < frames; j++)
        {
            if (f[j] == -1)
            {
                victim = j;
                break;
            }
            if (last[j] < minLast)
            {
                minLast = last[j];
                victim = j;
            }
        }
        f[victim] = page;
        last[victim] = i;
        faults++;
    }
    return faults;
}

int optimal(int frames, int ref[], int n)
{
    int f[32];
    for (int i = 0; i < frames; i++)
        f[i] = -1;
    int faults = 0;
    for (int i = 0; i < n; i++)
    {
        int page = ref[i], hit = 0;
        for (int j = 0; j < frames; j++)
            if (f[j] == page)
            {
                hit = 1;
                break;
            }
        if (hit)
            continue;
        int victim = -1, farthest = -1;
        for (int j = 0; j < frames; j++)
        {
            if (f[j] == -1)
            {
                victim = j;
                break;
            }
            int k;
            for (k = i + 1; k < n; k++)
                if (ref[k] == f[j])
                    break;
            if (k == n)
            {
                victim = j;
                break;
            }
            if (k > farthest)
            {
                farthest = k;
                victim = j;
            }
        }
        f[victim] = page;
        faults++;
    }
    return faults;
}

int main()
{
    int frames, n;
    printf("Frames: ");
    if (scanf("%d", &frames) != 1 || frames <= 0)
        return 0;
    printf("Length of reference string: ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;
    int ref[256];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &ref[i]);
    }
    int f1 = fifo(frames, ref, n), f2 = lru(frames, ref, n), f3 = optimal(frames, ref, n);
    printf("FIFO faults: %d\nLRU faults: %d\nOptimal faults: %d\n", f1, f2, f3);
    return 0;
}
