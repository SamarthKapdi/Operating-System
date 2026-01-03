#include <stdio.h>

// First Fit, Best Fit, Worst Fit memory allocation
int main()
{
    int m, n;
    printf("Enter number of blocks: ");
    if (scanf("%d", &m) != 1 || m <= 0)
        return 0;
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;
    int block[200], proc[200];
    if (m > 200)
        m = 200;
    if (n > 200)
        n = 200;
    printf("Enter block sizes: ");
    for (int i = 0; i < m; i++)
        scanf("%d", &block[i]);
    printf("Enter process sizes: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &proc[i]);
    int allocFF[200], allocBF[200], allocWF[200];
    for (int i = 0; i < n; i++)
    {
        allocFF[i] = allocBF[i] = allocWF[i] = -1;
    }
    // First Fit
    int bFF[200];
    for (int i = 0; i < m; i++)
        bFF[i] = block[i];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            if (bFF[j] >= proc[i])
            {
                allocFF[i] = j;
                bFF[j] -= proc[i];
                break;
            }
    }
    // Best Fit
    int bBF[200];
    for (int i = 0; i < m; i++)
        bBF[i] = block[i];
    for (int i = 0; i < n; i++)
    {
        int idx = -1, best = 1e9;
        for (int j = 0; j < m; j++)
            if (bBF[j] >= proc[i] && bBF[j] - proc[i] < best)
            {
                best = bBF[j] - proc[i];
                idx = j;
            }
        if (idx != -1)
        {
            allocBF[i] = idx;
            bBF[idx] -= proc[i];
        }
    }
    // Worst Fit
    int bWF[200];
    for (int i = 0; i < m; i++)
        bWF[i] = block[i];
    for (int i = 0; i < n; i++)
    {
        int idx = -1, worst = -1;
        for (int j = 0; j < m; j++)
            if (bWF[j] >= proc[i] && bWF[j] - proc[i] > worst)
            {
                worst = bWF[j] - proc[i];
                idx = j;
            }
        if (idx != -1)
        {
            allocWF[i] = idx;
            bWF[idx] -= proc[i];
        }
    }
    printf("\nProcess\tSize\tFF\tBF\tWF\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%s\t%s\t%s\n", i + 1, proc[i], allocFF[i] == -1 ? "NA" : "", allocBF[i] == -1 ? "NA" : "", allocWF[i] == -1 ? "NA" : "");
    // Show block indices for allocations separately for clarity
    printf("\nAllocations (block index):\n");
    for (int i = 0; i < n; i++)
        printf("P%d: FF=%d BF=%d WF=%d\n", i + 1, allocFF[i], allocBF[i], allocWF[i]);
    return 0;
}
