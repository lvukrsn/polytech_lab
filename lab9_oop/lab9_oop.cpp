#include <iostream>
#include <iomanip>
#include <clocale>
#include "telo.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "RUS");

    double speed;

    cout << "введите начальную скорость тела в м/с: ";
    cin >> speed;
    if (speed <= 0)
    {
        cout << "скорость должна быть больше нуля"<< endl;
        return 1;
    }
    cout << endl;
    cout << "таблица характеристик полета тела" << endl;
    cout << "начальная скорость: " << speed << " м/с" << endl;
    cout << "ускорение свободного падения: 9.8 м/с**2"<< endl;
    cout << fixed << setprecision(2);

    cout << setw(10) << "угол"
        << setw(20) << "дальность в метраъ"
        << setw(22) << "Высота в м" << endl;

    cout << "------------------------------------------------"
        << endl;
    for (int angle = 10; angle <= 80; angle += 5)
    {
        // делаем обьект
        telo body(speed, angle);

        // считаем дальность и высоту
        double range = body.CalcRange();
        double height = body.CalcMaxHeight();

        // результат
        cout << setw(10) << angle
            << setw(20) << range
            << setw(22) << height << endl;
    }

    cout << endl;

    cout << "Расчеты завершены!" << endl;

    return 0;
}
