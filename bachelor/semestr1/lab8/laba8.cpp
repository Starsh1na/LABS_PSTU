#include <iostream>
#include <cstdio>
#include <clocale>
using namespace std;

const int  NAME_LEN  = 50;              // максимальная длина строковых полей
const char FILE_NAME[] = "video.dat";   // основной двоичный файл
const char TEMP_NAME[] = "temp.dat";    // вспомогательный файл

// Структура "Видеокассета"
struct VHS
{
    char   film[NAME_LEN];      // название фильма
    char   director[NAME_LEN];  // режиссер
    int    duration;            // продолжительность, мин
    double price;               // цена
};

// Ввод одной структуры с клавиатуры
void inputVHS(VHS &t)
{
    cin.ignore(1000, '\n');              // очистка буфера после cin >>
    cout << "Название фильма: ";
    cin.getline(t.film, NAME_LEN);       // современный эквивалент gets()
    cout << "Режиссер: ";
    cin.getline(t.director, NAME_LEN);
    cout << "Продолжительность (мин): ";
    cin >> t.duration;
    cout << "Цена: ";
    cin >> t.price;
}

// 1. Формирование двоичного файла
void createFile(const char *fname)
{
    FILE *f = fopen(fname, "wb");
    if (f == NULL)
    {
        cout << "Ошибка открытия файла " << fname << " для записи!" << endl;
        return;
    }

    int n;
    cout << "Введите количество записей (не менее 5): ";
    cin >> n;
    if (n < 5) n = 5;                    // по методическим указаниям

    for (int i = 0; i < n; i++)
    {
        cout << "\nКассета N " << i + 1 << endl;
        VHS t;
        inputVHS(t);
        if (fwrite(&t, sizeof(VHS), 1, f) != 1)
            cout << "Ошибка записи в файл!" << endl;
    }
    fclose(f);
    cout << "\nФайл сформирован." << endl;
}

// 2. Печать содержимого двоичного файла
void printFile(const char *fname)
{
    FILE *f = fopen(fname, "rb");
    if (f == NULL)
    {
        cout << "Ошибка открытия файла " << fname << " для чтения!" << endl;
        return;
    }

    cout << "\nСодержимое файла " << fname << ":" << endl;
    VHS t;
    int i = 1;
    while (fread(&t, sizeof(VHS), 1, f) == 1)
    {
        cout << i << ". " << t.film << " | " << t.director << " | "
             << t.duration << " мин | " << t.price << " руб." << endl;
        i++;
    }
    fclose(f);
}

// 3. Поиск структур для удаления:
// возвращает true, если кассету нужно удалить
bool needDelete(const VHS &t, double limit)
{
    return t.price > limit;
}

// 4. Удаление всех кассет с ценой выше заданной
// (через вспомогательный файл)
void deleteRecords(const char *fname, double limit)
{
    FILE *f = fopen(fname, "rb");
    if (f == NULL)
    {
        cout << "Ошибка открытия файла " << fname << "!" << endl;
        return;
    }
    FILE *tmp = fopen(TEMP_NAME, "wb");
    if (tmp == NULL)
    {
        cout << "Ошибка открытия вспомогательного файла!" << endl;
        fclose(f);
        return;
    }

    VHS t;
    while (fread(&t, sizeof(VHS), 1, f) == 1)
        if (!needDelete(t, limit))       // переписываем нужные элементы
            if (fwrite(&t, sizeof(VHS), 1, tmp) != 1)
                cout << "Ошибка записи во вспомогательный файл!" << endl;

    fclose(f);
    fclose(tmp);
    remove(fname);                       // удаляем старый файл
    rename(TEMP_NAME, fname);            // подставляем вспомогательный
    cout << "\nУдалены кассеты с ценой выше " << limit << " руб." << endl;
}

// 5. Добавление 3 элементов в конец файла
void addRecords(const char *fname, int k)
{
    FILE *f = fopen(fname, "ab");        // режим добавления в конец
    if (f == NULL)
    {
        cout << "Ошибка открытия файла " << fname << "!" << endl;
        return;
    }

    for (int i = 0; i < k; i++)
    {
        cout << "\nНовая кассета N " << i + 1 << endl;
        VHS t;
        inputVHS(t);
        if (fwrite(&t, sizeof(VHS), 1, f) != 1)
            cout << "Ошибка записи в файл!" << endl;
    }
    fclose(f);
    cout << "\nДобавлено " << k << " кассет в конец файла." << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    createFile(FILE_NAME);               // формирование файла
    printFile(FILE_NAME);                // печать исходного файла

    double limit;
    cout << "\nВведите цену: ";
    cin >> limit;
    deleteRecords(FILE_NAME, limit);     // удаление по цене
    printFile(FILE_NAME);                // печать после удаления

    addRecords(FILE_NAME, 3);            // добавление 3 кассет в конец
    printFile(FILE_NAME);                // печать после добавления

    return 0;
}
