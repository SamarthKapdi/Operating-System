#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9090);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
    if (connect(s, (struct sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        printf("Connect failed\n");
        WSACleanup();
        return 0;
    }
    int a = 5, b = 7;
    char msg[64];
    sprintf(msg, "ADD %d %d", a, b);
    send(s, msg, (int)strlen(msg), 0);
    char buf[256];
    int r = recv(s, buf, sizeof(buf) - 1, 0);
    if (r > 0)
    {
        buf[r] = 0;
        printf("Result: %s\n", buf);
    }
    closesocket(s);
    WSACleanup();
    return 0;
}
