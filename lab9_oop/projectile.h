#pragma once
class projectile
{
private:
    double speed;
    double angle;
    double gravity;
    double ToRadians() const;

public:
    projectile(double startSpeed, double angleDegrees);
    double CalcRange() const;
    double CalcMaxHeight() const;
    double CalcVerticalStartSpeed() const;
    double CalcFlightTime() const;
    void SetSpeed(double newSpeed);
    void GetSpeed();
};