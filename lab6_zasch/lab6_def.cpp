#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;
int main()
{
    setlocale(LC_ALL, "RUS");
    fstream file("data.dat", ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        cout << "не получилось открытль фалй";
        return 1;
    }
    file.seekg(0, ios::end);
    int n = file.tellg() / sizeof(double);
    file.seekg(0, ios::beg);
    if (n == 0)
    {
        cout << "файл пустой";
        return 1;
    }
    vector<double> a(n);
    file.read((char*)a.data(), n * sizeof(double));
    cout << "исходные данные - ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;
    int min = 0, max = 0;
    for (int i = 1; i < n; i++)
    {
        if (a[i] < a[min])
            min = i;

        if (a[i] > a[max])
            max = i;
    }
    cout << "\nминимальное число - " << a[min] << endl;
    cout << "максимальное число - " << a[max] << endl;
    swap(a[min], a[max]);
    file.seekp(0, ios::beg);
    file.write((char*)a.data(), n * sizeof(double));
    file.close();
    cout << "\nитоговые данные - ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    cout << endl;
    return 0;
}
