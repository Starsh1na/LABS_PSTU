#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <new>
#include <limits>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int NEW_VALUE = -1;

// Чтение целого числа с проверкой корректности ввода.
bool readInt(const string& prompt, int& value) {
    cout << prompt;
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

// Формирование двумерного динамического массива.
int** createMatrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        return nullptr;
    }

    int** matrix = new (nothrow) int*[rows];
    if (matrix == nullptr) {
        return nullptr;
    }

    for (int i = 0; i < rows; ++i) {
        matrix[i] = new (nothrow) int[cols];
        if (matrix[i] == nullptr) {
            for (int k = 0; k < i; ++k) {
                delete[] matrix[k];
            }
            delete[] matrix;
            return nullptr;
        }
        for (int j = 0; j < cols; ++j) {
            matrix[i][j] = 10 + rand() % 90;
        }
    }

    return matrix;
}

// Печать двумерного массива.
void printMatrix(const string& title, int** matrix, int rows, int cols) {
    cout << title << " (" << rows << " x " << cols << "):\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cout << setw(4) << matrix[i][j];
        }
        cout << '\n';
    }
    cout << '\n';
}

// Удаление двумерного динамического массива.
void deleteMatrix(int** matrix, int rows) {
    if (matrix == nullptr) {
        return;
    }
    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

// Добавление строки в позицию position (0..rows).
int** insertRow(int** matrix, int rows, int cols, int position, int value) {
    if (position < 0 || position > rows) {
        return nullptr;
    }

    int** result = new (nothrow) int*[rows + 1];
    if (result == nullptr) {
        return nullptr;
    }

    for (int i = 0; i < rows + 1; ++i) {
        result[i] = new (nothrow) int[cols];
        if (result[i] == nullptr) {
            for (int k = 0; k < i; ++k) {
                delete[] result[k];
            }
            delete[] result;
            return nullptr;
        }
    }

    for (int i = 0; i < position; ++i) {
        for (int j = 0; j < cols; ++j) {
            result[i][j] = matrix[i][j];
        }
    }
    for (int j = 0; j < cols; ++j) {
        result[position][j] = value;
    }
    for (int i = position; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result[i + 1][j] = matrix[i][j];
        }
    }

    return result;
}

// Добавление столбца в позицию position (0..cols).
int** insertColumn(int** matrix, int rows, int cols, int position, int value) {
    if (position < 0 || position > cols) {
        return nullptr;
    }

    int** result = new (nothrow) int*[rows];
    if (result == nullptr) {
        return nullptr;
    }

    for (int i = 0; i < rows; ++i) {
        result[i] = new (nothrow) int[cols + 1];
        if (result[i] == nullptr) {
            for (int k = 0; k < i; ++k) {
                delete[] result[k];
            }
            delete[] result;
            return nullptr;
        }

        for (int j = 0; j < position; ++j) {
            result[i][j] = matrix[i][j];
        }
        result[i][position] = value;
        for (int j = position; j < cols; ++j) {
            result[i][j + 1] = matrix[i][j];
        }
    }

    return result;
}

int main() {
    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    srand(static_cast<unsigned>(time(nullptr)));

    cout << "Лабораторная работа № 10. Вариант 11.\n";
    cout << "Динамические массивы. Добавление строки и столбца.\n\n";

    int rows = 0;
    int cols = 0;
    if (!readInt("Введите количество строк: ", rows) || rows <= 0) {
        cerr << "Ошибка: количество строк должно быть положительным.\n";
        return 1;
    }
    if (!readInt("Введите количество столбцов: ", cols) || cols <= 0) {
        cerr << "Ошибка: количество столбцов должно быть положительным.\n";
        return 1;
    }

    int** matrix = createMatrix(rows, cols);
    if (matrix == nullptr) {
        cerr << "Ошибка: не удалось выделить память под массив.\n";
        return 1;
    }

    printMatrix("Исходный массив", matrix, rows, cols);

    int rowPosition = 0;
    if (!readInt("Введите номер строки для добавления (1.." +
                     to_string(rows + 1) + "): ", rowPosition) ||
        rowPosition < 1 || rowPosition > rows + 1) {
        cerr << "Ошибка: неверный номер строки.\n";
        deleteMatrix(matrix, rows);
        return 1;
    }

    int** withRow = insertRow(matrix, rows, cols, rowPosition - 1, NEW_VALUE);
    if (withRow == nullptr) {
        cerr << "Ошибка: не удалось добавить строку.\n";
        deleteMatrix(matrix, rows);
        return 1;
    }
    deleteMatrix(matrix, rows);
    matrix = withRow;
    ++rows;

    int colPosition = 0;
    if (!readInt("Введите номер столбца для добавления (1.." +
                     to_string(cols + 1) + "): ", colPosition) ||
        colPosition < 1 || colPosition > cols + 1) {
        cerr << "Ошибка: неверный номер столбца.\n";
        deleteMatrix(matrix, rows);
        return 1;
    }

    int** withColumn = insertColumn(matrix, rows, cols, colPosition - 1, NEW_VALUE);
    if (withColumn == nullptr) {
        cerr << "Ошибка: не удалось добавить столбец.\n";
        deleteMatrix(matrix, rows);
        return 1;
    }
    deleteMatrix(matrix, rows);
    matrix = withColumn;
    ++cols;

    cout << "Добавленные строка и столбец заполнены значением "
         << NEW_VALUE << ".\n\n";
    printMatrix("Массив после добавления строки и столбца", matrix, rows, cols);

    deleteMatrix(matrix, rows);
    cout << "Память освобождена.\n";
    return 0;
}
