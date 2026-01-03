#include <windows.h>
#include <stdio.h>

int main()
{
    // Simple user-mode serial port interaction (not a kernel driver)
    // Adjust COM port as needed
    const char *portName = "\\\\.\\COM3"; // Use \\.\COMx format
    HANDLE h = CreateFileA(portName, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    if (h == INVALID_HANDLE_VALUE)
    {
        printf("Failed to open %s\n", portName);
        return 0;
    }
    DCB dcb = {0};
    dcb.DCBlength = sizeof(DCB);
    if (!GetCommState(h, &dcb))
    {
        printf("GetCommState failed\n");
        CloseHandle(h);
        return 0;
    }
    dcb.BaudRate = CBR_9600;
    dcb.ByteSize = 8;
    dcb.Parity = NOPARITY;
    dcb.StopBits = ONESTOPBIT;
    if (!SetCommState(h, &dcb))
    {
        printf("SetCommState failed\n");
        CloseHandle(h);
        return 0;
    }
    COMMTIMEOUTS to = {0};
    to.ReadIntervalTimeout = 50;
    to.ReadTotalTimeoutConstant = 50;
    to.WriteTotalTimeoutConstant = 50;
    SetCommTimeouts(h, &to);
    const char *msg = "Hello device!\r\n";
    DWORD wr = 0;
    WriteFile(h, msg, (DWORD)strlen(msg), &wr, NULL);
    char buf[128];
    DWORD rd = 0;
    ReadFile(h, buf, sizeof(buf) - 1, &rd, NULL);
    buf[rd] = 0;
    printf("Read: %s\n", buf);
    CloseHandle(h);
    return 0;
}
