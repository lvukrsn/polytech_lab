
#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    int a[10][10];
    int sum;
    srand(time(0));
    ofstream create("data.dat");
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            a[i][j] = rand() % 100;

            create << a[i][j] << " ";
        }
        create << endl;
    }
    create.close();
    ifstream fin("data.dat");
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            fin >> a[i][j];
    fin.close();
    for (int j = 0; j < 10; j++)
    {
        sum = 0;
        for (int i = 0; i < 10; i++)
            sum += a[i][j];
        if (sum % 2 == 0)
        {
            for (int i = 0; i < 10; i++)
                a[i][j] = 0;
        }
    }
    ofstream fout("result.res");
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
            fout << a[i][j] << " ";

        fout << endl;
    }
    fout.close();
    ofstream fb("result.bin", ios::binary);
    fb.write((char*)a, sizeof(a));
    fb.close();
    cout << "Итоговая матрица:" << endl;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
            cout << a[i][j] << "\t";

        cout << endl;
    }
    cout << "\nФайлы успешно созданы!" << endl;
    return 0;
}
