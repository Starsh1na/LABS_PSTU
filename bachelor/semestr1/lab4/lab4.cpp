#include <iostream>
#include <cstdlib>
#include <ctime>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");
    srand(time(0));

    const int MAX_SIZE = 100;
    int a[MAX_SIZE];
    int size = 15;

    // 1. Формирование и 2. Печать
    cout << "Исходный массив (" << size << " элементов):\n";
    for (int i = 0; i < size; i++) {
        a[i] = rand() % 50 - 10;
        cout << a[i] << " ";
    }
    cout << "\n";

    // 3. Удаление 5 последних и печать
    size -= 5;
    cout << "\nПосле удаления 5 последних элементов:\n";
    for (int i = 0; i < size; i++) cout << a[i] << " ";
    cout << "\n";

    // 4. Добавление 3 элементов в начало
    for (int i = size - 1; i >= 0; i--) {
        a[i + 3] = a[i];
    }
    size += 3;
    a[0] = a[1] + 2;
    a[1] = a[2] + 2;
    a[2] = a[3] + 2;

    // 5. Печать итогового массива
    cout << "\nПосле добавления 3 элементов в начало:\n";
    for (int i = 0; i < size; i++) cout << a[i] << " ";
    cout << "\n";

    return 0;
}