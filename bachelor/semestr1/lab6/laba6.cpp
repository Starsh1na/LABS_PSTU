#include <iostream>
#include <cstring>
#include <clocale>
using namespace std;

const int LEN = 255;   // максимальная длина строки по условию

// Классификация слова:
// 1 - только цифры, 2 - только буквы, 3 - буквы и цифры
int classify(const char *w)
{
    bool dig = false, let = false;
    for (int i = 0; w[i]; i++)
    {
        if (w[i] >= '0' && w[i] <= '9') dig = true;
        else let = true;
    }
    if (dig && !let) return 1;
    if (!dig && let) return 2;
    return 3;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    char s[LEN + 1];
    cout << "Введите строку (в конце - точка): ";
    cin.getline(s, LEN + 1);   // современный эквивалент gets(s)

    char onlyDigits[2 * LEN + 1] = "";
    char onlyLetters[2 * LEN + 1] = "";
    char digitsAndLetters[2 * LEN + 1] = "";

    char *p = s;
    while (*p && *p != '.')
    {
        while (*p == ' ' || *p == '\t') p++;   // пропускаем пробелы
        if (!*p || *p == '.') break;

        char word[LEN + 1];
        int k = 0;
        while (*p && *p != ' ' && *p != '\t' && *p != '.')
            word[k++] = *p++;
        word[k] = '\0';

        switch (classify(word))
        {
        case 1: strcat(onlyDigits, word);
                strcat(onlyDigits, " ");        break;
        case 2: strcat(onlyLetters, word);
                strcat(onlyLetters, " ");       break;
        case 3: strcat(digitsAndLetters, word);
                strcat(digitsAndLetters, " ");  break;
        }
    }

    cout << "\nСлова только из цифр: " << onlyDigits << endl;
    cout << "Слова только из букв: " << onlyLetters << endl;
    cout << "Слова из букв и цифр: " << digitsAndLetters << endl;

    cout << "\nПреобразованная строка:" << endl;
    cout << onlyDigits << onlyLetters << digitsAndLetters << endl;

    return 0;
}
