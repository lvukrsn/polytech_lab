#include "telo.h"
#include <cmath>
telo::telo(double startSpeed, double angleDegrees)
{
    speed = startSpeed;
    angle = angleDegrees;
    gravity = 9.81;
}
double telo::ToRadians() const
{
    return angle * acos(-1.0) / 180.0;
}
double telo::CalcRange() const
{
    double rad = ToRadians();
    return speed * speed * sin(2 * rad) / gravity;
}
double telo::CalcMaxHeight() const
{
    double rad = ToRadians();

    return speed * speed * sin(rad) * sin(rad)
        / (2 * gravity);
}