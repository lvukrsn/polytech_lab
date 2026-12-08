#include <iostream>
#include <fstream>
using namespace std;
int main()
{
    setlocale(LC_ALL, "RUS");
    int a[10][10];
    ifstream fin("data.dat");
    if (!fin.is_open())
    {
        cout << "не получилось открыть фалй";
        return 1;
    }
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (!(fin >> a[i][j]))
            {
                cout << "не получилось прочитать инуф";
                fin.close();
                return 1;
            }
        }
    }
    fin.close();
    cout << "мсходная матрица:\n\n";
    for (int i = 0; i < 10; i++)
    {
        cout << "Первая строка: ";
        for (int j = 0; j < 10; j++)
        {
            cout <<"a"<<i<<""<<j<<": "<<a[i][j] << "->" << " ";
        }
        cout << endl;
    }
    cout << "\nсуммы столбцов:\n";
    for (int j = 0; j < 10; j++)
    {
        int sum = 0;
        for (int i = 0; i < 10; i++)
        {
            sum += a[i][j];
        }
        cout << "столбец " << j + 1 << ": " << sum;
        if (sum % 2 == 0)
        {
            cout << " - обнулили";
            for (int i = 0; i < 10; i++)
            {
                a[i][j] = 0;
            }
        }
        cout << endl;
    }
    ofstream fout("result.res");
    if (!fout.is_open())
    {
        cout << "не получилось создать result.res";
        return 1;
    }
    for (int i = 0; i < 10; i++)
    {
        fout << "*";
        for (int j = 0; j < 10; j++)
        {
            fout << a[i][j];

            if (j < 9)
                fout << "!";
        }
        fout << endl;
    }
    fout.close();
    ofstream fout_bin("result_bin.res",ios::binary);
    if (!fout_bin.is_open())
    {
        cout << "не получилось создать result.res";
        return 1;
    }
    for (int i = 0; i < 10; i++)
    {
        fout << "*";
        for (int j = 0; j < 10; j++)
        {
            fout << a[i][j];

            if (j < 9)
                fout << "!";
        }
        fout << endl;
    }
    cout << "\nитоговая матрица:\n\n";
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            cout << a[i][j] << "\t";
        }
        cout << endl;
    }
    cout << "\nфайл сохранен result.res";
    system("pause");
    return 0;
}