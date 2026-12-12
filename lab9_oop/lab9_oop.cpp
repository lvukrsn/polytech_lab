#include <iostream>
#include <iomanip>
#include <clocale>
#include "projectile.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "RUS");
    double speed;
    cout << "\tвведите начальную скорость снежка (projectile) в м/с: ";
    cin >> speed;
    if (speed <= 0)
    {
        cout << "\tскорость должна быть больше нуля"<< endl;
        return 1;
    }
    cout << endl;
    cout << "\tначальная скорость - " << speed << " м/с" << endl;
    cout << fixed << setprecision(2);
    cout << setw(10) << "\tугол"
        << setw(15) << "\tдальность"
        << setw(18) << "\tвысота" << endl;

    cout << "\t------------------------------------------------"
        << endl;
    for (int angle = 10; angle <= 80; angle += 5)
    {
        projectile snzehok(speed, angle);
        double range = snzehok.CalcRange();
        double height = snzehok.CalcMaxHeight();
        cout << setw(10) << angle
            << setw(20) << range << " м"
            << setw(22) << height <<" м" << endl;
    }
    cout << endl;
    return 0;
}
