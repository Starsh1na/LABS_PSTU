#include <iostream>
#include <cstdio>
#include <cctype>
#include <string>
#include <clocale>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int MAX_LINE = 256;
const char* const F1_NAME = "F1.txt";
const char* const F2_NAME = "F2.txt";

// Символ-разделитель слов: пробельные символы и знаки пунктуации ASCII.
bool isSeparator(unsigned char c) {
    if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
        return true;
    }
    if (c < 128) {
        return ispunct(static_cast<int>(c)) != 0;
    }
    return false;
}

// Количество символов UTF-8 (а не байтов).
size_t utf8Length(const string& text) {
    size_t count = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) {
            ++count;
        }
    }
    return count;
}

// Поиск самого короткого слова в одной строке.
bool findShortestWord(const string& line, string& shortest) {
    string current;
    bool found = false;
    size_t bestLength = 0;

    auto considerWord = [&]() {
        if (current.empty()) {
            return;
        }
        size_t length = utf8Length(current);
        if (!found || length < bestLength) {
            found = true;
            bestLength = length;
            shortest = current;
        }
        current.clear();
    };

    for (unsigned char c : line) {
        if (isSeparator(c)) {
            considerWord();
        } else {
            current.push_back(static_cast<char>(c));
        }
    }
    considerWord();

    return found;
}

// Формирование файла F1 не менее чем из 10 строк.
bool createFile(const char* fileName) {
    const char* lines[] = {
        "Утро выдалось тихим, ясным.",
        "Студенты выполняют лабораторную работу.",
        "Библиотека была полна тишины.",
        "Мы обсуждали новый проект по информатике.",
        "На улице шёл мелкий осенний дождь.",
        "Преподаватель объяснил сложную тему.",
        "Кот спит на тёплом подоконнике.",
        "Завтра состоится важная конференция.",
        "Программа завершилась без ошибок.",
        "Друзья встретились после долгой разлуки.",
        "Ветер шумит в кронах старых деревьев.",
        "Работа сдана досрочно."
    };

    FILE* file = fopen(fileName, "w");
    if (file == nullptr) {
        return false;
    }

    for (const char* line : lines) {
        if (fputs(line, file) == EOF || fputc('\n', file) == EOF) {
            fclose(file);
            return false;
        }
    }

    return fclose(file) == 0;
}

// Построчная печать файла.
bool printFile(const char* fileName) {
    FILE* file = fopen(fileName, "r");
    if (file == nullptr) {
        return false;
    }

    char buffer[MAX_LINE];
    while (fgets(buffer, MAX_LINE, file) != nullptr) {
        cout << buffer;
    }

    bool ok = ferror(file) == 0;
    if (fclose(file) != 0) {
        ok = false;
    }
    return ok;
}

// Поиск номера строки с самым коротким словом во всём файле.
bool findShortestLine(const char* fileName, int& lineNumber, string& shortest) {
    FILE* file = fopen(fileName, "r");
    if (file == nullptr) {
        return false;
    }

    char buffer[MAX_LINE];
    int currentLine = 0;
    bool found = false;
    size_t bestLength = 0;

    while (fgets(buffer, MAX_LINE, file) != nullptr) {
        ++currentLine;
        string word;
        if (findShortestWord(buffer, word)) {
            size_t length = utf8Length(word);
            if (!found || length < bestLength) {
                found = true;
                bestLength = length;
                lineNumber = currentLine;
                shortest = word;
            }
        }
    }

    bool ok = ferror(file) == 0;
    if (fclose(file) != 0) {
        ok = false;
    }
    return found && ok;
}

// Копирование всех строк, кроме строки с номером skipLine.
bool copyExceptLine(const char* sourceName, const char* targetName, int skipLine) {
    FILE* source = fopen(sourceName, "r");
    if (source == nullptr) {
        return false;
    }

    FILE* target = fopen(targetName, "w");
    if (target == nullptr) {
        fclose(source);
        return false;
    }

    char buffer[MAX_LINE];
    int currentLine = 0;
    bool ok = true;

    while (fgets(buffer, MAX_LINE, source) != nullptr) {
        ++currentLine;
        if (currentLine != skipLine) {
            if (fputs(buffer, target) == EOF) {
                ok = false;
                break;
            }
        }
    }

    if (ferror(source) != 0) {
        ok = false;
    }
    if (fclose(source) != 0) {
        ok = false;
    }
    if (fclose(target) != 0) {
        ok = false;
    }
    return ok;
}

int main() {
    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Лабораторная работа № 9. Вариант 11.\n";
    cout << "Строковый ввод-вывод. Копирование строк файла.\n\n";

    if (!createFile(F1_NAME)) {
        cerr << "Ошибка: не удалось сформировать файл " << F1_NAME << ".\n";
        return 1;
    }

    cout << "Содержимое файла F1:\n";
    if (!printFile(F1_NAME)) {
        cerr << "Ошибка чтения файла " << F1_NAME << ".\n";
        return 1;
    }

    int lineNumber = 0;
    string shortestWord;
    if (!findShortestLine(F1_NAME, lineNumber, shortestWord)) {
        cerr << "Ошибка: не удалось найти самое короткое слово.\n";
        return 1;
    }

    cout << "\nСамое короткое слово: \"" << shortestWord << "\"";
    cout << " (длина " << utf8Length(shortestWord) << " симв.).\n";
    cout << "Номер строки с этим словом: " << lineNumber << ".\n";

    if (!copyExceptLine(F1_NAME, F2_NAME, lineNumber)) {
        cerr << "Ошибка копирования файла.\n";
        return 1;
    }

    cout << "\nСодержимое файла F2 (все строки, кроме строки № "
         << lineNumber << "):\n";
    if (!printFile(F2_NAME)) {
        cerr << "Ошибка чтения файла " << F2_NAME << ".\n";
        return 1;
    }

    cout << "\nГотово: строка № " << lineNumber
         << " исключена при копировании.\n";
    return 0;
}
