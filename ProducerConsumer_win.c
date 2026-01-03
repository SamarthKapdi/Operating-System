#include <windows.h>
#include <stdio.h>

#define BUFFER_SIZE 8
int buffer[BUFFER_SIZE];
int inIdx = 0, outIdx = 0, count = 0;

HANDLE mutex;      // protects buffer
HANDLE emptySlots; // counts empty slots
HANDLE fullSlots;  // counts filled items

DWORD WINAPI producer(LPVOID lpParam)
{
    int items = (int)(intptr_t)lpParam;
    for (int i = 0; i < items; i++)
    {
        WaitForSingleObject(emptySlots, INFINITE); // wait for empty slot
        WaitForSingleObject(mutex, INFINITE);
        int item = i + 1;
        buffer[inIdx] = item;
        inIdx = (inIdx + 1) % BUFFER_SIZE;
        count++;
        printf("Produced %d (count=%d)\n", item, count);
        ReleaseMutex(mutex);
        ReleaseSemaphore(fullSlots, 1, NULL);
        Sleep(50);
    }
    return 0;
}

DWORD WINAPI consumer(LPVOID lpParam)
{
    int items = (int)(intptr_t)lpParam;
    for (int i = 0; i < items; i++)
    {
        WaitForSingleObject(fullSlots, INFINITE); // wait for filled slot
        WaitForSingleObject(mutex, INFINITE);
        int item = buffer[outIdx];
        outIdx = (outIdx + 1) % BUFFER_SIZE;
        count--;
        printf("Consumed %d (count=%d)\n", item, count);
        ReleaseMutex(mutex);
        ReleaseSemaphore(emptySlots, 1, NULL);
        Sleep(80);
    }
    return 0;
}

int main()
{
    int nProd = 16, nCons = 16;
    mutex = CreateMutex(NULL, FALSE, NULL);
    emptySlots = CreateSemaphore(NULL, BUFFER_SIZE, BUFFER_SIZE, NULL);
    fullSlots = CreateSemaphore(NULL, 0, BUFFER_SIZE, NULL);

    HANDLE hp = CreateThread(NULL, 0, producer, (LPVOID)(intptr_t)nProd, 0, NULL);
    HANDLE hc = CreateThread(NULL, 0, consumer, (LPVOID)(intptr_t)nCons, 0, NULL);

    WaitForSingleObject(hp, INFINITE);
    WaitForSingleObject(hc, INFINITE);

    CloseHandle(hp);
    CloseHandle(hc);
    CloseHandle(mutex);
    CloseHandle(emptySlots);
    CloseHandle(fullSlots);
    return 0;
}
