#include "pch.h"
#include "Header.h"
#include <cmath>
const double PI = 3.14159265358979323846;
const double EPS = 0.000000000001;

double MySin(double x)              //синус
{
    x = fmod(x, 2 * PI);
    double sum = x;
    double term = x;
    for (int n = 1; n < 100; n++)
    {
        term *= -x * x / ((2 * n) * (2 * n + 1));
        sum += term;
        if (fabs(term) < EPS)
            break;
    }
    return sum;
}
double MyCos(double x)              //косинус
{
    x = fmod(x, 2 * PI);
    double sum = 1;
    double term = 1;
    for (int n = 1; n < 100; n++)
    {
        term *= -x * x / ((2 * n - 1) * (2 * n));
        sum += term;
        if (fabs(term) < EPS)
            break;
    }
    return sum;
}
double MyTan(double x)              //тангегс
{
    double c = MyCos(x);
    if (fabs(c) < EPS)
        return NAN;
    return MySin(x) / c;
}
double MyLn(double x)               //нат лоагрифм
{
    if (x <= 0)
        return NAN;
    double y = (x - 1) / (x + 1);
    double sum = 0;
    double power = y;
    for (int n = 0; n < 100000; n++)
    {
        double term = power / (2 * n + 1);
        sum += term;
        if (fabs(term) < EPS)
            break;
        power *= y * y;
    }
    return 2 * sum;
}
double MyAsin(double x)             //arcsin
{
    if (x < -1 || x > 1)
        return NAN;
    double sum = x;
    double term = x;
    for (int n = 0; n < 10000; n++)
    {
        term *= ((2.0 * n + 1) * (2.0 * n + 1) * x * x) /
            (2.0 * (n + 1) * (2.0 * n + 3));
        sum += term;
        if (fabs(term) < EPS)
            break;
    }
    return sum;
}
double MyAtan(double x)             //arctan
{
    if (x > 1)
        return PI / 2 - MyAtan(1 / x);
    if (x < -1)
        return -PI / 2 - MyAtan(1 / x);
    double sum = x;
    double term = x;
    for (int n = 1; n < 10000; n++)
    {
        term *= -x * x * (2 * n - 1) / (2 * n + 1);
        sum += term;
        if (fabs(term) < EPS)
            break;
    }
    return sum;
}