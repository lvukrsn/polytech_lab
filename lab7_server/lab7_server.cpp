#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <iostream>
#include <locale>
#include <winsock2.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;
#define SERVERADDR "127.0.0.1"
#define PORT 10000
#define PRINTNUSERS if (users) printf("%i пользователей on-line\n",users);else printf("No User on line\n");
DWORD WINAPI ClientProc(LPVOID clientSocket);
int users = 0;
int main()
{
    setlocale(LC_ALL, "RUS");
    WSADATA wsaData;
    printf("server starting...\n");
    if (WSAStartup(MAKEWORD(2, 2), &wsaData))
    {
        printf("Error WSAStartup %i\n", WSAGetLastError());
        return -1;
    }
    SOCKET mysocket;
    mysocket = socket(AF_INET, SOCK_STREAM, 0);
    if ((mysocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0)
    {
        // Ошибка!
        printf("Error socket %i\n", WSAGetLastError());
        WSACleanup(); // Деиницилизация библиотеки Winsock
        return -1;
    }
    sockaddr_in local_addr = {};
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(PORT);
    local_addr.sin_addr.s_addr = 0;
    if (bind(mysocket, (sockaddr*)&local_addr, sizeof(local_addr)))
    {
        // Ошибка
        printf("Error bind %d\n", WSAGetLastError());
        closesocket(mysocket); // закрываем сокет!
        WSACleanup();
        return -1;
    }
    if (listen(mysocket, 0x100))
    {
        // Ошибка
        printf("Error listen %d\n", WSAGetLastError());
        closesocket(mysocket);
        WSACleanup();
        return -1;
    }
    cout << "сервер запущен, жду клиента " << endl;
    SOCKET clientSocket;
    sockaddr_in client_addr;
    int client_addr_size = sizeof(client_addr);
    while ((clientSocket = accept(mysocket, (sockaddr*)&client_addr, &client_addr_size)))
    {
        users++;
        HOSTENT* hst;
        hst = gethostbyaddr((char *)&client_addr.sin_addr.s_addr, 4, AF_INET);
        printf("+%s [%s] на связи!\n",
            (hst) ? hst->h_name : "", inet_ntoa(client_addr.sin_addr));
        PRINTNUSERS
            DWORD thID;
        CreateThread(NULL, NULL, ClientProc, &clientSocket, NULL, &thID);
    }

    cout << "клиент подключен " << endl;
    char symbol;
    int result = recv(clientSocket, &symbol, 1, 0);
    if (result == 1)
    {
        cout << "полученный символ " << symbol << endl;
        char answer[100];
        if ((symbol >= 'A' && symbol <= 'Z') ||
            (symbol >= 'a' && symbol <= 'z'))
        {
            strcpy_s(answer, "передана буква ");
        }
        else if (symbol >= '0' && symbol <= '9')
        {
            strcpy_s(answer, "передана цифра");
        }
        else
        {
            strcpy_s(answer, "другой символ ");
        }
        send(clientSocket, answer, (int)strlen(answer), 0);
        cout << "ответ отправлен клиенту " << endl;
    }
    else
    {
        cout << "не смог принять даныне ";
    }
    closesocket(clientSocket);
    closesocket(mysocket);
    WSACleanup();
    return 0;
}
DWORD WINAPI ClientProc(LPVOID client_socket)
{
    SOCKET my_sock;
    my_sock = ((SOCKET*)client_socket)[0];
    char buff[20 * 1024];
#define sHELLO "Хеллоу студент!\r\n"
    // отправляем клиенту приветствие
    send(my_sock, sHELLO, sizeof(sHELLO), 0);
    // цикл эхо-ервера: прием строки от клиента и возвращение ее клиенту
    int bytes_recv;
    while ((bytes_recv = recv(my_sock, &buff[0], sizeof(buff), 0)) && bytes_recv != SOCKET_ERROR)
        send(my_sock, &buff[0], bytes_recv, 0);
    // если мы здесь, то произошел выход из цикла по причине
    // возращения функцией recv ошибки – соединение с клиентом разорвано
    users--; // уменьшаем счетчик активных клиентов
    printf("дисконнектед\n"); PRINTNUSERS
        // закрываем сокет
        closesocket(my_sock);
    return 0;


}