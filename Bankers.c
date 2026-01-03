#include <stdio.h>

int main()
{
    int nProc, nRes;
    printf("Processes: ");
    if (scanf("%d", &nProc) != 1 || nProc <= 0)
        return 0;
    printf("Resources: ");
    if (scanf("%d", &nRes) != 1 || nRes <= 0)
        return 0;
    int alloc[20][20], max[20][20], need[20][20], avail[20];
    printf("Enter Allocation matrix (%d x %d):\n", nProc, nRes);
    for (int i = 0; i < nProc; i++)
        for (int j = 0; j < nRes; j++)
            scanf("%d", &alloc[i][j]);
    printf("Enter Max matrix (%d x %d):\n", nProc, nRes);
    for (int i = 0; i < nProc; i++)
        for (int j = 0; j < nRes; j++)
            scanf("%d", &max[i][j]);
    printf("Enter Available vector (%d):\n", nRes);
    for (int j = 0; j < nRes; j++)
        scanf("%d", &avail[j]);

    for (int i = 0; i < nProc; i++)
        for (int j = 0; j < nRes; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    int finish[20] = {0}, safeSeq[20], count = 0;
    while (count < nProc)
    {
        int found = 0;
        for (int i = 0; i < nProc; i++)
            if (!finish[i])
            {
                int ok = 1;
                for (int j = 0; j < nRes; j++)
                    if (need[i][j] > avail[j])
                    {
                        ok = 0;
                        break;
                    }
                if (ok)
                {
                    for (int j = 0; j < nRes; j++)
                        avail[j] += alloc[i][j];
                    finish[i] = 1;
                    safeSeq[count++] = i;
                    found = 1;
                }
            }
        if (!found)
        {
            printf("System is NOT in safe state.\n");
            return 0;
        }
    }
    printf("Safe sequence: ");
    for (int i = 0; i < nProc; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");
    return 0;
}
