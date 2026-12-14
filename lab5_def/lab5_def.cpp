
#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <locale>

using namespace std;

double fillAndAverage(int** arr, int size) {
    double sum = 0.0;

    cout << "\nМатрица размером " << size << "x" << size << ":\n";

    // Заполнение матрицы случайными числами от 0 до 10
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            arr[i][j] = rand() % 11;
            sum += arr[i][j];
        }
    }

    // Вывод матрицы
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cout << setw(3) << arr[i][j] << " ";
        }
        cout << endl;
    }

    return sum / (size * size);
}

int main() {
    setlocale(LC_ALL, "RUS");
    srand(static_cast<unsigned int>(time(nullptr)));

    int n1, n2;

    cout << "Введите размер стороны первой матрицы: ";
    cin >> n1;

    cout << "Введите размер стороны второй матрицы: ";
    cin >> n2;

    if (!cin || n1 <= 0 || n2 <= 0) {
        cout << "Ошибка: размеры должны быть положительными числами.\n";
        return 1;
    }

    // Создание первой матрицы
    int** arr1 = new int*[n1];

    for (int i = 0; i < n1; i++) {
        arr1[i] = new int[n1];
    }

    // Создание второй матрицы
    int** arr2 = new int*[n2];

    for (int i = 0; i < n2; i++) {
        arr2[i] = new int[n2];
    }

    // Заполнение матриц и вычисление средних значений
    double avg1 = fillAndAverage(arr1, n1);

    cout << "Среднее арифметическое первой матрицы: "
         << avg1 << "\n\n";

    double avg2 = fillAndAverage(arr2, n2);

    cout << "Среднее арифметическое второй матрицы: "
         << avg2 << "\n\n";

    // Освобождение памяти первой матрицы
    for (int i = 0; i < n1; i++) {
        delete[] arr1[i];
    }
    delete[] arr1;

    // Освобождение памяти второй матрицы
    for (int i = 0; i < n2; i++) {
        delete[] arr2[i];
    }
    delete[] arr2;

    system("pause");
    return 0;
}