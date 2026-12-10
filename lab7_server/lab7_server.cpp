#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <locale>
#include <new>
#include <winsock2.h>
#include <windows.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;
#define PORT 10000
DWORD WINAPI ClientProc(LPVOID clientSocket);
volatile LONG users = 0;
int main()
{
    setlocale(LC_ALL, "RUS");
    WSADATA wsaData;
    printf("сервер запускается\n");
    if (WSAStartup(MAKEWORD(2, 2), &wsaData))
    {
        printf("Ошибка WSAStartup: %d\n", WSAGetLastError());
        return -1;
    }
    SOCKET mysocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (mysocket == INVALID_SOCKET)
    {
        printf("Ошибка socket: %d\n", WSAGetLastError());
        WSACleanup();
        return -1;
    }
    sockaddr_in local_addr = {};
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(PORT);
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(mysocket, (sockaddr*)&local_addr, sizeof(local_addr)) == SOCKET_ERROR)
    {
        printf("ошибка bind - \n", WSAGetLastError());
        closesocket(mysocket);
        WSACleanup();
        return -1;
    }
    if (listen(mysocket, SOMAXCONN) == SOCKET_ERROR)
    {
        printf("ошибка listen: \n", WSAGetLastError());
        closesocket(mysocket);
        WSACleanup();
        return -1;
    }
    printf("сервер запущен, жду клиентов \n");
    while (true)
    {
        sockaddr_in client_addr = {};
        int client_addr_size = sizeof(client_addr);
        SOCKET clientSocket = accept(
            mysocket,
            (sockaddr*)&client_addr,
            &client_addr_size
        );
        if (clientSocket == INVALID_SOCKET)
        {
            printf("ошибка accept - \n", WSAGetLastError());
            break;
        }
        printf("подключился клиент: %s\n", inet_ntoa(client_addr.sin_addr));
        SOCKET* pClientSocket = new (std::nothrow) SOCKET(clientSocket);
        if (pClientSocket == nullptr)
        {
            printf("не получилось выделить память для клиента\n");
            closesocket(clientSocket);
            continue;
        }
        LONG count = InterlockedIncrement(&users);
        printf("сейчас подключено клиентов: %ld\n", count);
        HANDLE hThread = CreateThread(NULL,0,ClientProc,pClientSocket,0,NULL);
        if (hThread == NULL)
        {
            printf("не получилось создать поток \n", GetLastError());
            delete pClientSocket;
            closesocket(clientSocket);
            count = InterlockedDecrement(&users);
            printf("сейчас подключено клиентов - \n", count);
        }
        else
        {
            CloseHandle(hThread);
        }
    }
    closesocket(mysocket);
    WSACleanup();
    return 0;
}

DWORD WINAPI ClientProc(LPVOID clientSocket)
{
    SOCKET my_sock = *static_cast<SOCKET*>(clientSocket);
    delete static_cast<SOCKET*>(clientSocket);
    char symbol[100];

    while (true)
    {
        int bytes_recv = recv(my_sock, symbol, 100, 0);

        if (strcmp(symbol, "quit") == 0)
        {
            printf("завершение работы клиента\n");
            break;
        }
        if (bytes_recv == SOCKET_ERROR)
        {
            int error = WSAGetLastError();
            if (error == WSAECONNRESET)
            {
                printf("клиент принудительно закрыл соединение\n");
            }
            else
            {
                printf("ошибка приема данных: %d\n", error);
            }
            break;
        }

        //printf("получен символ - \n", symbol);
        cout << "получен символ - " << symbol << "\n" << endl;
        const char* answer;
        if (strcmp(symbol, "quit") == 0)
        {
            printf("завершение работы клиента\n");
            break;

        }
        if ((symbol[0] >= 'A' && symbol[0] <= 'Z') ||
            (symbol[0] >= 'a' && symbol[0] <= 'z'))
        {
            answer = "передана буква";
        }
        else if (symbol[0] >= '0' && symbol[0] <= '9')
        {
            answer = "передана цифра";
        }
        else
        {
            answer = "передан другой символ";
        }

        int result = send(my_sock, answer, (int)strlen(answer), 0);

        if (result == SOCKET_ERROR)
        {
            printf("ошибка отправки: %d\n", WSAGetLastError());
            break;
        }
        else
        {
            printf("отправил ответ клиенту\n");
        }
    }
    closesocket(my_sock);

    LONG count = InterlockedDecrement(&users);

    printf("клиент отключился, осталось клиентов: %ld\n", count);

    return 0;
}
