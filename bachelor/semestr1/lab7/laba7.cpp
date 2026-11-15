#include <iostream>
#include <clocale>
using namespace std;

// а) умножение десятичных дробей (вещественные числа)
double mult(double a, double b)
{
    return a * b;
}

// Обыкновенная дробь: числитель и знаменатель
struct Fraction
{
    int num;   // числитель
    int den;   // знаменатель
};

// НОД для сокращения дроби
int gcd(int a, int b)
{
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0)
    {
        int r = a % b;
        a = b;
        b = r;
    }
    return (a == 0) ? 1 : a;
}

// Сокращение дроби
Fraction reduce(Fraction f)
{
    if (f.den < 0) { f.num = -f.num; f.den = -f.den; }
    int g = gcd(f.num, f.den);
    f.num /= g;
    f.den /= g;
    return f;
}

// б) умножение обыкновенных дробей -
// перегрузка той же функции mult для типа Fraction
Fraction mult(Fraction f1, Fraction f2)
{
    Fraction r;
    r.num = f1.num * f2.num;
    r.den = f1.den * f2.den;
    return reduce(r);
}

// Печать дроби
void printFraction(const char *title, Fraction f)
{
    cout << title << f.num << "/" << f.den << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    // а) десятичные дроби
    double a, b;
    cout << "Введите две десятичные дроби: ";
    cin >> a >> b;
    cout << "mult(a, b) = " << mult(a, b) << endl;

    // б) обыкновенные дроби
    Fraction f1, f2;
    cout << "\nВведите числитель и знаменатель первой дроби: ";
    cin >> f1.num >> f1.den;
    cout << "Введите числитель и знаменатель второй дроби: ";
    cin >> f2.num >> f2.den;

    printFraction("Первая дробь:  ", f1);
    printFraction("Вторая дробь:  ", f2);
    printFraction("Произведение:  ", mult(f1, f2));

    return 0;
}
