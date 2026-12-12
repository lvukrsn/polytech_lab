#pragma once
class projectile
{
private:
    double speed;    // начальная скорость
    double angle;    // угол броска
    double gravity;  // ускорение свободного падения
    double ToRadians() const;

public:
    projectile(double startSpeed, double angleDegrees);
    double CalcRange() const;
    double CalcMaxHeight() const;
};

