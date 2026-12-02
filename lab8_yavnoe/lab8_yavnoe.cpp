#include <iostream>
#include <iomanip>
#include <cmath>
#include <Windows.h>

using namespace std;

// Тип указателя на математическую функцию
using MathFunction = double(*)(double);

int main()
{
    setlocale(LC_ALL, "Russian");

    // Загружаем DLL
    HMODULE library = LoadLibraryW(L"lab8.dll");

    if (library == NULL)
    {
        cout << "Ошибка загрузки DLL! Код: "
            << GetLastError() << endl;
        system("pause");
        return 1;
    }

    // Получаем адреса функций
    MathFunction MySin = reinterpret_cast<MathFunction>(
        GetProcAddress(library, "MySin"));

    MathFunction MyCos = reinterpret_cast<MathFunction>(
        GetProcAddress(library, "MyCos"));

    MathFunction MyTan = reinterpret_cast<MathFunction>(
        GetProcAddress(library, "MyTan"));

    MathFunction MyLn = reinterpret_cast<MathFunction>(
        GetProcAddress(library, "MyLn"));

    MathFunction MyAsin = reinterpret_cast<MathFunction>(
        GetProcAddress(library, "MyAsin"));

    MathFunction MyAtan = reinterpret_cast<MathFunction>(
        GetProcAddress(library, "MyAtan"));

    // Проверяем, удалось ли получить все функции
    if (!MySin || !MyCos || !MyTan ||
        !MyLn || !MyAsin || !MyAtan)
    {
        cout << "Ошибка получения адресов функций!" << endl;
        FreeLibrary(library);
        system("pause");
        return 1;
    }

    cout << fixed << setprecision(10);

    // Сравниваем функции DLL со стандартными функциями
    for (int i = 1; i <= 9; i++)
    {
        double x = i / 10.0;

        cout << "\nx = " << x << endl;

        cout << "MySin:  " << MySin(x) << " | " << sin(x) << endl;
        cout << "MyCos:  " << MyCos(x) << " | " << cos(x) << endl;
        cout << "MyTan:  " << MyTan(x) << " | " << tan(x) << endl;
        cout << "MyLn:   " << MyLn(x) << " | " << log(x) << endl;
        cout << "MyAsin: " << MyAsin(x) << " | " << asin(x) << endl;
        cout << "MyAtan: " << MyAtan(x) << " | " << atan(x) << endl;

        cout << "------------------------------------" << endl;
    }

    // Выгружаем DLL
    FreeLibrary(library);

    system("pause");
    return 0;
}
