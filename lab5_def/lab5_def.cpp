#include <iomanip>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <locale>

using namespace std;

double fillAndAverage(int* arr, int size) {
    double sum = 0.0;

    cout << "массив (размером " << size << "): ";
    int N;														// размер стороны матрицы
    cout << "введите размер стороны матрицы: ";
    cin >> N; // иниц размера стороны матрицы
    int** arr1 = new int* [N];								// создание двумерного массива
    for (int i = 0; i < N; i++) {
        arr1[i] = new int[N];									// создание строк матрицы
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            arr1[i][j] = rand() % 11;							// заполнение матрицы случайными числами от 0 до 10
        }
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            arr1[i][j] = rand() % 3;
            //cout << arr1[i][j] << " ";
            sum += arr1[i][j];
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            std::cout << setw(3) << arr1[i][j] << " ";					//вывод новой матрицы
        }
        std::cout << std::endl;
    }
    return sum / (size * size);
}
int main() {
    setlocale(LC_ALL, "RUS");
    srand(time(0));
    int n1;
    cout << "введите размер стороны первого массива: ";
    cin >> n1;
    int n2;
    cout << "введите размер стороны второго массива: ";
    cin >> n2;
    int** arr1 = new int* [n1];
    int** arr2 = new int* [n2];
    for (int i = 0; i < n1; i++) {
        arr1[i] = new int[n1];
    }
    for (int i = 0; i < n2; i++) {
        arr2[i] = new int[n2];
    }
    double avg1 = fillAndAverage(*arr1, n1);
    cout << "срзнач 1 массива: " << avg1 << "\n\n";
    double avg2 = fillAndAverage(*arr2, n2);
    cout << "срзнач 2 массива: " << avg2 << "\n\n";
    for (int i = 0; i < n1; i++) {
        delete[] arr1[i];
    }
    delete[] arr1;
    for (int i = 0; i < n2; i++) {
        delete[] arr2[i];
    }
    delete[] arr2;
    system("pause");
    return 0;
}
