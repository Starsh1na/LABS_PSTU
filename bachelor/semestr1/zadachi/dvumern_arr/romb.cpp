#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, ".65001");

    int rows, cols;
    cout << "Строк: ";
    cin >> rows;
    cout << "Столбцов: ";
    cin >> cols;

    int arr[100][100];

    // Центр матрицы
    int x = rows / 2;
    int y = cols / 2;

    int m;
    if (rows < cols) {
        m = rows;
    } else {
        m = cols;
    }
    int r = (m - 1) / 2; // Радиус

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // Считаем расстояние по вертикали
            int di = i - x;
            if (di < 0) {
                di = -di;
            }

            // Считаем расстояние по горизонтали
            int dj = j - y;
            if (dj < 0) {
                dj = -dj;
            }

            // Если сумма расстояний не больше радиуса — внутри ромба
            if (di + dj <= r) {
                arr[i][j] = 1;
            } else {
                arr[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}