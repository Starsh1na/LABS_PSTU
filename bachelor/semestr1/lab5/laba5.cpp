#include <iostream>
#include <cstdlib>
#include <ctime>
#include <clocale>
using namespace std;

const int MAX = 10;   // максимальный размер матрицы

// Проверка упорядоченности строки:
//  1 - строка упорядочена по возрастанию,
// -1 - строка упорядочена по убыванию,
//  0 - строка не упорядочена
int checkOrder(const int a[][MAX], int m, int row)
{
    bool asc = true, desc = true;
    for (int j = 0; j < m - 1; j++)
    {
        if (a[row][j] >= a[row][j + 1]) asc = false;
        if (a[row][j] <= a[row][j + 1]) desc = false;
    }
    if (asc) return 1;
    if (desc) return -1;
    return 0;
}

// Сортировка строки по возрастанию (обменами)
void sortRowAsc(int a[][MAX], int m, int row)
{
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - 1 - i; j++)
            if (a[row][j] > a[row][j + 1])
            {
                int t = a[row][j];
                a[row][j] = a[row][j + 1];
                a[row][j + 1] = t;
            }
}

// Печать матрицы
void printMatrix(const int a[][MAX], int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            cout << a[i][j] << "\t";
        cout << endl;
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    int a[MAX][MAX];
    int n, m;

    cout << "Введите число строк n (1..10): ";
    cin >> n;
    cout << "Введите число столбцов m (1..10): ";
    cin >> m;
    if (n < 1 || n > MAX || m < 1 || m > MAX)
    {
        cout << "Некорректный размер матрицы" << endl;
        return 1;
    }

    srand((unsigned)time(NULL));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            a[i][j] = rand() % 21 - 10;   // числа от -10 до 10

    cout << "\nИсходная матрица:" << endl;
    printMatrix(a, n, m);

    for (int i = 0; i < n; i++)
        if (checkOrder(a, m, i) != -1)    // строка не упорядочена по убыванию
            sortRowAsc(a, m, i);

    cout << "\nМатрица после обработки:" << endl;
    printMatrix(a, n, m);

    return 0;
}
