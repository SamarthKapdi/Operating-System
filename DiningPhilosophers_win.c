#include <windows.h>
#include <stdio.h>

#define N 5
HANDLE chopstick[N];

DWORD WINAPI philosopher(LPVOID lpParam)
{
    int id = (int)(intptr_t)lpParam;
    int left = id;
    int right = (id + 1) % N;
    // prevent deadlock: odd philosophers pick right first
    for (int i = 0; i < 5; i++)
    {
        printf("Philosopher %d thinking...\n", id);
        Sleep(30);
        if (id % 2 == 0)
        {
            WaitForSingleObject(chopstick[left], INFINITE);
            WaitForSingleObject(chopstick[right], INFINITE);
        }
        else
        {
            WaitForSingleObject(chopstick[right], INFINITE);
            WaitForSingleObject(chopstick[left], INFINITE);
        }
        printf("Philosopher %d eating...\n", id);
        Sleep(40);
        ReleaseMutex(chopstick[left]);
        ReleaseMutex(chopstick[right]);
    }
    return 0;
}

int main()
{
    for (int i = 0; i < N; i++)
        chopstick[i] = CreateMutex(NULL, FALSE, NULL);
    HANDLE th[N];
    for (int i = 0; i < N; i++)
        th[i] = CreateThread(NULL, 0, philosopher, (LPVOID)(intptr_t)i, 0, NULL);
    WaitForMultipleObjects(N, th, TRUE, INFINITE);
    for (int i = 0; i < N; i++)
    {
        CloseHandle(th[i]);
        CloseHandle(chopstick[i]);
    }
    return 0;
}
