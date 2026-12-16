#include "projectile.h"
#include <cmath>
#include <iostream>
projectile::projectile(double startSpeed, double angleDegrees)
{
    speed = startSpeed;
    angle = angleDegrees;
    gravity = 9.81;
}
double projectile::ToRadians() const
{
    return angle * acos(-1.0) / 180.0;
}
double projectile::CalcRange() const
{
    double rad = ToRadians();
    return speed * speed * sin(2 * rad) / gravity;
}
double projectile::CalcMaxHeight() const
{
    double rad = ToRadians();
    return (speed * speed * sin(rad) * sin(rad) / (2 * gravity));
}

double projectile::CalcVerticalStartSpeed() const
{
    double rad = ToRadians();
    return (speed * sin(rad));
}

double projectile::CalcFlightTime() const {
    double rad = ToRadians();
    return ((2*speed*sin(rad))/gravity);
}
void projectile::SetSpeed(double newSpeed)
{
    if (newSpeed > 0)
    {
        speed = newSpeed;
    }
}
void projectile::GetSpeed() {
    std::cout<<speed;
}
//геттеры сеттеры оператор