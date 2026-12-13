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

    // Центр матрицы
    int x = rows / 2;
    int y = cols / 2;

    int m;
    if (rows < cols) {
        m = rows;
    } else {
        m = cols;
    }
    int r = (m - 1) / 2; // радиус

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // Расстояние по вертикали (по модулю)
            int di = i - x;
            if (di < 0) {
                di = -di;
            }

            // Расстояние по горизонтали (по модулю)
            int dj = j - y;
            if (dj < 0) {
                dj = -dj;
            }

            int sum = di + dj;
            if (sum > r) {
                cout << "  ";   // снаружи — два пробела для выравнивания
            } else if (sum == r) {
                cout << "1 ";
            } else {
                cout << "0 ";
            }
        }
        cout << endl;
    }
    return 0;
}