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
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(9090);
    bind(s, (struct sockaddr *)&addr, sizeof(addr));
    listen(s, 1);
    printf("RPC Server listening on port 9090...\n");
    SOCKET c;
    struct sockaddr_in cli;
    int clen = sizeof(cli);
    while ((c = accept(s, (struct sockaddr *)&cli, &clen)) != INVALID_SOCKET)
    {
        char buf[256];
        int r = recv(c, buf, sizeof(buf) - 1, 0);
        if (r <= 0)
        {
            closesocket(c);
            continue;
        }
        buf[r] = 0;
        // very simple RPC: "ADD a b" -> returns a+b
        int a, b;
        if (sscanf(buf, "ADD %d %d", &a, &b) == 2)
        {
            char out[64];
            sprintf(out, "%d", a + b);
            send(c, out, (int)strlen(out), 0);
        }
        else
        {
            const char *msg = "ERR";
            send(c, msg, (int)strlen(msg), 0);
        }
        closesocket(c);
    }
    closesocket(s);
    WSACleanup();
    return 0;
}
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9090);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    bind(s, (struct sockaddr *)&addr, sizeof(addr));
    listen(s, 1);
    printf("RPC Server listening on 127.0.0.1:9090\n");
    SOCKET c = accept(s, NULL, NULL);
    char buf[128];
    int len = recv(c, buf, sizeof(buf) - 1, 0);
    if (len <= 0)
    {
        printf("No request\n");
        closesocket(c);
        closesocket(s);
        WSACleanup();
        return 0;
    }
    buf[len] = 0; // expected: "ADD a b"
    int a, b;
    if (sscanf(buf, "ADD %d %d", &a, &b) == 2)
    {
        char resp[64];
        sprintf(resp, "%d", a + b);
        send(c, resp, (int)strlen(resp), 0);
        printf("Handled ADD %d %d -> %s\n", a, b, resp);
    }
    else
    {
        char resp[] = "ERR";
        send(c, resp, (int)strlen(resp), 0);
    }
    closesocket(c);
    closesocket(s);
    WSACleanup();
    return 0;
}
