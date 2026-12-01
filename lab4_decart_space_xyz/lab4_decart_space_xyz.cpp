
#include <iostream>
using namespace std;

int main()
{
    double x, y, z;
    cin >> x >> y >> z;

    double a = x - 3;
    double b = y - 3;
    double c = z - 3;

    double sphere = a * a + b * b + c * c;

    double cylinder = sphere - (a + b + c) * (a + b + c) / 3; //L**2 = (OP * vec)**2 / abs(vec)**2 => a*1 + b*1 + c*1 => a+b+c
                                                              //vec**2 = 1**1 + 1**1 + 1**1 = 3
                                                              //L = (a + b + c)**2/3    
    if (sphere > 4)
        cout << "Zone 1";
    else if (cylinder <= 0.25)
        cout << "Zone 3";
    else
        cout << "Zone 2";

    return 0;
}
