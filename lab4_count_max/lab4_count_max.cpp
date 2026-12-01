#include <iostream>
#include <iomanip>
#include <locale>
#include <ctime>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");
    srand(time(0));
    int N;
    cout << "Введите количество элементов массива: ";
    cin >> N;
    if (N <= 0) {
        cout << "Ошибка: размер массива должен быть больше 0." << endl;
        return 1;
    }
    int* arr = new int[N];

    cout << "Случайный массив: ";

    for (int i = 0; i < N; i++) {
        arr[i] = rand() % 2;
        cout << arr[i] << " ";
    }

    cout << endl;

    int maxCount = 0;

    for (int i = 0; i < N; i++) {
        int currentCount = 0;

        for (int j = 0; j < N; j++) {
            if (arr[i] == arr[j]) {
                currentCount++;
            }
        }

        if (currentCount > maxCount) {
            maxCount = currentCount;
        }
    }
    if (maxCount == 1) {
        cout << "все числа разные" << endl;
    } else {
        cout << "Чаще всего встречаются (по " << maxCount << " раз(а)): " << endl;
    }

    for (int i = 0; i < N; i++) {
        bool alreadyPrinted = false;

        for (int k = 0; k < i; k++) {
            if (arr[k] == arr[i]) {
                alreadyPrinted = true;
                break;
            }
        }

        if (alreadyPrinted) continue;

        int currentCount = 0;

        for (int j = 0; j < N; j++) {
            if (arr[i] == arr[j]) {
                currentCount++;
            }
        }

        if (currentCount == maxCount) {
            cout << arr[i] << " ";
        }
    }

    cout << endl;
    cout << "Максимальное количество повторений: " << maxCount << endl;

    delete[] arr;

    system("pause");
    return 0;
}