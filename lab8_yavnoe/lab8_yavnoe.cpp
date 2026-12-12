#include <iostream>
#include <iomanip>
#include <cmath>
#include <Windows.h>

using namespace std;
using MathFunction = double(*)(double);
int main()
{
    setlocale(LC_ALL, "RUS");
    HMODULE library = LoadLibraryW(L"lab8.dll"); //загрузить либу через поиск по названию
    if (library == NULL)
    {
        cout << "ошибка  загрузки длл"<< GetLastError() << endl;
        system("pause");
        return 1;
    }
    MathFunction MySin = reinterpret_cast<MathFunction>(
        GetProcAddress(library, "MySin")); //найти функцию внутри длл и получить ее адрес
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
    cout << fixed << setprecision(10);
    for (int i = 1; i <= 9; i++)
    {
        double x = i / 10.0;
        cout << "\nx = " << x << endl;
        cout << "mysin - " << MySin(x) << " | " << sin(x) << endl; // сравниваем работу длл с дефолтными функ
        cout << "mycos - " << MyCos(x) << " | " << cos(x) << endl;
        cout << "mytan - " << MyTan(x) << " | " << tan(x) << endl;
        cout << "myln - " << MyLn(x) << " | " << log(x) << endl;
        cout << "myasin - " << MyAsin(x) << " | " << asin(x) << endl;
        cout << "myatan - " << MyAtan(x) << " | " << atan(x) << endl;
        cout << "------------------------------------" << endl;
    }
    FreeLibrary(library); // закрываем длл
    system("pause");
    return 0;
}
