
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;
#define PORT 10000
int main()
{
    setlocale(LC_ALL, "RUS");
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET)
    {
        cout << "не получилось создать сокет ";
        WSACleanup();
        return 1;
    }
    sockaddr_in serverAddress = {};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    InetPtonA(AF_INET, "127.0.0.1", &serverAddress.sin_addr);
    cout << "подключаюсь к серверу " << endl;
    if (connect(clientSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "ошибка подключения к серверу ";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }
    cout << "подключение установлено " << endl;
    char symbol;
    cout << "введите букву или цифру - ";
    cin >> symbol;
    if (send(clientSocket, &symbol, 1, 0) == SOCKET_ERROR)
    {
        cout << "ошибка отправки ";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }
    char buffer[100] = {};
    int result = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (result > 0)
    {
        buffer[result] = '\0';
        cout << "сервер ответил " << buffer << endl;
    }
    else
    {
        cout << "не получилось принять ответ ";
    }
    closesocket(clientSocket);
    WSACleanup();
    return 0;
}