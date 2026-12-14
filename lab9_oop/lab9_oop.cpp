#include "projectile.h"
#include <iostream>
#include <iomanip>
#include <clocale>
#include <cstdlib>

int main() {
    setlocale(LC_ALL, "Russian");
    double speed;
    std::cout << "\tвведите начальную скорость снежка (projectile) в м/с: ";
    std::cin >> speed;
    if (speed <= 0)
    {
        std::cout << "\tскорость должна быть больше нуля"<< std::endl;
        return 1;
    }
    std::cout << "\tначальная скорость - " << speed << " м/с\n" << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::setw(10) << "\tугол" <<
    std::setw(15) << "\tдальность" <<
    std::setw(18) << "\tмакс высота" <<
    //std::setw(20)<<"\tвертикальная скорость\n" << 
        //std::setw(20)<<"\tвремя полета\n"<< 
    std::endl;

    for (int angle = 10; angle <= 80; angle += 5)
    {
        projectile ball(speed, angle);
        double range = ball.CalcRange();
        double height = ball.CalcMaxHeight();
        std::cout << std::setw(10) << angle
            << std::setw(20) << range << " м"
            << std::setw(22) << height << " м"
           // << std::setw(20) << ball.CalcVerticalStartSpeed() << " м/с"
            //<<std::setw(20) << ball.CalcFlightTime() << " сек"
            << std::endl;
    }
    //добавил setspeed(); в .h и в .cpp
    return 0;
}
