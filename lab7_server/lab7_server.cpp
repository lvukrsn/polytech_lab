
#include <iostream>
#include <winsock2.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;
#define PORT 10000
int main()
{
    setlocale(LC_ALL, "RUS");
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET)
    {
        cout << "не удалось создать сокет\n";
        WSACleanup();
        return 1;
    }
    sockaddr_in serverAddress = {};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "не получилось привязать сокет " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }
    if (listen(serverSocket, 1) == SOCKET_ERROR)
    {
        cout << "не получилось запустить сервер ";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }
    cout << "сервер запущен, жду клиента " << endl;
    SOCKET clientSocket = accept(serverSocket, NULL, NULL);
    if (clientSocket == INVALID_SOCKET)
    {
        cout << "ошибка подключения клиента ";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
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
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}