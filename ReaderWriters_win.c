#include <windows.h>
#include <stdio.h>

// Readers-Writers (writers-preference) using mutex + semaphores
int readCount = 0;
HANDLE mutexRC;    // protects readCount
HANDLE rwMutex;    // excludes writers/readers from critical section
HANDLE writerPref; // writers-preference control

void enterReader()
{
    WaitForSingleObject(writerPref, INFINITE); // block if writer waiting
    WaitForSingleObject(mutexRC, INFINITE);
    readCount++;
    if (readCount == 1)
        WaitForSingleObject(rwMutex, INFINITE); // first reader locks resource
    ReleaseMutex(mutexRC);
    ReleaseSemaphore(writerPref, 1, NULL);
}

void leaveReader()
{
    WaitForSingleObject(mutexRC, INFINITE);
    readCount--;
    if (readCount == 0)
        ReleaseMutex(rwMutex); // last reader unlocks resource
    ReleaseMutex(mutexRC);
}

void enterWriter()
{
    WaitForSingleObject(writerPref, INFINITE); // signal writer intent
    WaitForSingleObject(rwMutex, INFINITE);
}

void leaveWriter()
{
    ReleaseMutex(rwMutex);
    ReleaseSemaphore(writerPref, 1, NULL); // release writer intent
}

DWORD WINAPI readerThread(LPVOID lpParam)
{
    int id = (int)(intptr_t)lpParam;
    for (int i = 0; i < 5; i++)
    {
        enterReader();
        printf("Reader %d reading...\n", id);
        Sleep(30);
        leaveReader();
        Sleep(20);
    }
    return 0;
}

DWORD WINAPI writerThread(LPVOID lpParam)
{
    int id = (int)(intptr_t)lpParam;
    for (int i = 0; i < 5; i++)
    {
        enterWriter();
        printf("Writer %d writing...\n", id);
        Sleep(50);
        leaveWriter();
        Sleep(70);
    }
    return 0;
}

int main()
{
    mutexRC = CreateMutex(NULL, FALSE, NULL);
    rwMutex = CreateMutex(NULL, FALSE, NULL);
    writerPref = CreateSemaphore(NULL, 1, 1, NULL);

    HANDLE threads[6];
    threads[0] = CreateThread(NULL, 0, writerThread, (LPVOID)(intptr_t)1, 0, NULL);
    threads[1] = CreateThread(NULL, 0, readerThread, (LPVOID)(intptr_t)1, 0, NULL);
    threads[2] = CreateThread(NULL, 0, readerThread, (LPVOID)(intptr_t)2, 0, NULL);
    threads[3] = CreateThread(NULL, 0, writerThread, (LPVOID)(intptr_t)2, 0, NULL);
    threads[4] = CreateThread(NULL, 0, readerThread, (LPVOID)(intptr_t)3, 0, NULL);
    threads[5] = CreateThread(NULL, 0, writerThread, (LPVOID)(intptr_t)3, 0, NULL);

    WaitForMultipleObjects(6, threads, TRUE, INFINITE);
    for (int i = 0; i < 6; i++)
        CloseHandle(threads[i]);
    CloseHandle(mutexRC);
    CloseHandle(rwMutex);
    CloseHandle(writerPref);
    return 0;
}
