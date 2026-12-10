#define _WINSOCK_DEPRECATED_NO_WARNINGS
#pragma comment (lib, "ws2_32.lib")
#include <stdio.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>
#include <locale>
#include <iostream>
#define PORT 10000
#define SERVERADDR "127.0.0.1"
int main()
{
    setlocale(LC_ALL, "RUS");
    WSAData wsaData;
    char buff[1024];
    printf("клиент запущен\n");
    if (WSAStartup(MAKEWORD(2, 2), (WSADATA*)&wsaData))
    {
        printf("WSAStart ошибка %i\n", WSAGetLastError());
        return -1;
    }
    SOCKET my_sock;
    my_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (my_sock == INVALID_SOCKET)
    {
        printf("socket() ошибка %i\n", WSAGetLastError());
        return -1;
    }
    sockaddr_in dest_addr = {};
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(PORT);
    HOSTENT* hst;
    if (inet_addr(SERVERADDR) != INADDR_NONE)
        dest_addr.sin_addr.s_addr = inet_addr(SERVERADDR);
    else
        if (hst = gethostbyname(SERVERADDR))
            ((unsigned long*)&dest_addr.sin_addr)[0] =
            ((unsigned long**)hst->h_addr_list)[0][0];
        else
        {
            printf("неверный ип адрес %s\n", SERVERADDR);
            closesocket(my_sock);
            WSACleanup();
            return -1;
        }
    if (connect(my_sock, (sockaddr*)&dest_addr, sizeof(dest_addr)))
    {
        printf("ошибка подкл %i\n", WSAGetLastError());
        return -1;
    }
    printf("соединение с %s успешно установлено\n\
         наберите quit для завершения\n\n", SERVERADDR);
    char input[100];
    while (true)
    {
        printf("введите символ: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("ошибка чтения ввода\n");
            break;
        }

        input[strcspn(input, "\r\n")] = '\0';

        //if (strcmp(input, "quit") == 0)
        //{
        //    printf("завершение работы клиента\n");
        //    break;
        //}

        //if (strlen(input) != 1)
        //{
        //    printf("введите только один символ!\n");
        //    continue;
        //}

        //char symbol = input[0];

        int sent = send(my_sock, input, 100, 0);

        if (sent == SOCKET_ERROR || sent == 0)
        {
            printf("ошибка отправки: %d\n", WSAGetLastError());
            break;
        }

        //printf("отправлен символ: \n", input);
        std::cout << "отправлен символ " << input << "\n" << std::endl;
        int received = recv(my_sock, buff, sizeof(buff) - 1, 0);

        if (received > 0)
        {
            buff[received] = '\0';
            printf("ответ сервера: %s\n", buff);
        }
        else if (received == 0)
        {
            printf("сервер закрыл соединение\n");
            break;
        }
        else
        {
            printf("ошибка получения ответа: %d\n", WSAGetLastError());
            break;
        }
    }
    closesocket(my_sock);
    WSACleanup();

    return 0;
}