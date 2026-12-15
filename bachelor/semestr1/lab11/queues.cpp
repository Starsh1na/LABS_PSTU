// Лабораторная работа № 11. Вариант 11.
// Абстрактный тип данных – ОЧЕРЕДИ.
// Однонаправленная и двунаправленная очереди на базе связного списка:
// начало очереди (голова) — head, конец очереди (хвост) — tail.
// Действия с очередью: добавление в начало, в конец, по индексу,
// перед/после заданного элемента, удаление и добавление k элементов
// с заданного индекса, сортировка вставками, очистка памяти.

#include <iostream>
#include <sstream>
#include <string>
#include <clocale>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace std;

// ============================================================================
//                        ОДНОНАПРАВЛЕННЫЙ СПИСОК
// ============================================================================

struct Node1 {
    int value;
    Node1* next;
    explicit Node1(int v) : value(v), next(nullptr) {}
};

class SinglyQueue {
private:
    Node1* head;
    Node1* tail;

    Node1* nodeAt(int index) const {
        Node1* cur = head;
        for (int i = 0; i < index && cur != nullptr; ++i) {
            cur = cur->next;
        }
        return cur;
    }

public:
    SinglyQueue() : head(nullptr), tail(nullptr) {}
    ~SinglyQueue() { clear(); }
    SinglyQueue(const SinglyQueue&) = delete;
    SinglyQueue& operator=(const SinglyQueue&) = delete;

    bool empty() const { return head == nullptr; }

    int size() const {
        int count = 0;
        for (Node1* cur = head; cur != nullptr; cur = cur->next) {
            ++count;
        }
        return count;
    }

    // Удаление всей очереди (освобождение памяти).
    void clear() {
        Node1* cur = head;
        while (cur != nullptr) {
            Node1* next = cur->next;
            delete cur;
            cur = next;
        }
        head = nullptr;
        tail = nullptr;
    }

    // Добавление элемента в начало очереди (в голову).
    void pushFront(int v) {
        Node1* node = new Node1(v);
        node->next = head;
        head = node;
        if (tail == nullptr) {
            tail = node;
        }
    }

    // Добавление элемента в конец очереди (в хвост).
    void pushBack(int v) {
        Node1* node = new Node1(v);
        if (tail == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    // Добавление по индексу (0 — голова, size() — хвост).
    bool insertAt(int index, int v) {
        int n = size();
        if (index < 0 || index > n) {
            return false;
        }
        if (index == 0) {
            pushFront(v);
            return true;
        }
        if (index == n) {
            pushBack(v);
            return true;
        }
        Node1* prev = nodeAt(index - 1);
        Node1* node = new Node1(v);
        node->next = prev->next;
        prev->next = node;
        return true;
    }

    // Добавление перед первым элементом со значением value.
    bool insertBefore(int value, int v) {
        if (head == nullptr) {
            return false;
        }
        if (head->value == value) {
            pushFront(v);
            return true;
        }
        Node1* prev = head;
        while (prev->next != nullptr && prev->next->value != value) {
            prev = prev->next;
        }
        if (prev->next == nullptr) {
            return false;
        }
        Node1* node = new Node1(v);
        node->next = prev->next;
        prev->next = node;
        return true;
    }

    // Добавление после первого элемента со значением value.
    bool insertAfter(int value, int v) {
        Node1* cur = head;
        while (cur != nullptr && cur->value != value) {
            cur = cur->next;
        }
        if (cur == nullptr) {
            return false;
        }
        Node1* node = new Node1(v);
        node->next = cur->next;
        cur->next = node;
        if (cur == tail) {
            tail = node;
        }
        return true;
    }

    // Удаление элемента по индексу.
    bool eraseAt(int index) {
        int n = size();
        if (index < 0 || index >= n) {
            return false;
        }
        Node1* prev = nullptr;
        Node1* cur = head;
        for (int i = 0; i < index; ++i) {
            prev = cur;
            cur = cur->next;
        }
        if (prev == nullptr) {
            head = cur->next;
        } else {
            prev->next = cur->next;
        }
        if (cur == tail) {
            tail = prev;
        }
        delete cur;
        return true;
    }

    // Удаление k элементов, начиная с индекса index.
    int eraseK(int index, int k) {
        int n = size();
        if (index < 0 || index >= n || k <= 0) {
            return 0;
        }
        int removed = 0;
        while (removed < k && index < size() && eraseAt(index)) {
            ++removed;
        }
        return removed;
    }

    // Добавление k элементов из массива values, начиная с индекса index.
    int insertK(int index, int k, const int* values) {
        int n = size();
        if (index < 0 || index > n || k <= 0 || values == nullptr) {
            return 0;
        }
        for (int i = 0; i < k; ++i) {
            insertAt(index + i, values[i]);
        }
        return k;
    }

    // Сортировка очереди вставками: ascending = true — по возрастанию,
    // ascending = false — по убыванию.
    void sortInsertion(bool ascending = true) {
        if (head == nullptr || head->next == nullptr) {
            return;
        }
        Node1* sorted = nullptr;
        Node1* cur = head;
        while (cur != nullptr) {
            Node1* next = cur->next;
            Node1** pos = &sorted;
            while (*pos != nullptr &&
                   (ascending ? (*pos)->value <= cur->value
                              : (*pos)->value >= cur->value)) {
                pos = &(*pos)->next;
            }
            cur->next = *pos;
            *pos = cur;
            cur = next;
        }
        head = sorted;
        tail = head;
        while (tail->next != nullptr) {
            tail = tail->next;
        }
    }

    // Классические операции очереди: enqueue — в хвост, dequeue — из головы.
    void enqueue(int v) { pushBack(v); }
    bool dequeue() { return eraseAt(0); }

    string toString() const {
        if (head == nullptr) {
            return "(пустая)";
        }
        ostringstream out;
        for (Node1* cur = head; cur != nullptr; cur = cur->next) {
            if (cur != head) {
                out << ' ';
            }
            out << cur->value;
        }
        return out.str();
    }
};

// ============================================================================
//                        ДВУНАПРАВЛЕННЫЙ СПИСОК
// ============================================================================

struct Node2 {
    int value;
    Node2* next;
    Node2* prev;
    explicit Node2(int v) : value(v), next(nullptr), prev(nullptr) {}
};

class DoublyQueue {
private:
    Node2* head;
    Node2* tail;

    Node2* nodeAt(int index) const {
        Node2* cur = head;
        for (int i = 0; i < index && cur != nullptr; ++i) {
            cur = cur->next;
        }
        return cur;
    }

public:
    DoublyQueue() : head(nullptr), tail(nullptr) {}
    ~DoublyQueue() { clear(); }
    DoublyQueue(const DoublyQueue&) = delete;
    DoublyQueue& operator=(const DoublyQueue&) = delete;

    bool empty() const { return head == nullptr; }

    int size() const {
        int count = 0;
        for (Node2* cur = head; cur != nullptr; cur = cur->next) {
            ++count;
        }
        return count;
    }

    // Удаление всей очереди (освобождение памяти).
    void clear() {
        Node2* cur = head;
        while (cur != nullptr) {
            Node2* next = cur->next;
            delete cur;
            cur = next;
        }
        head = nullptr;
        tail = nullptr;
    }

    // Добавление элемента в начало очереди (в голову).
    void pushFront(int v) {
        Node2* node = new Node2(v);
        node->next = head;
        if (head != nullptr) {
            head->prev = node;
        } else {
            tail = node;
        }
        head = node;
    }

    // Добавление элемента в конец очереди (в хвост).
    void pushBack(int v) {
        Node2* node = new Node2(v);
        node->prev = tail;
        if (tail != nullptr) {
            tail->next = node;
        } else {
            head = node;
        }
        tail = node;
    }

    // Добавление по индексу (0 — голова, size() — хвост).
    bool insertAt(int index, int v) {
        int n = size();
        if (index < 0 || index > n) {
            return false;
        }
        if (index == 0) {
            pushFront(v);
            return true;
        }
        if (index == n) {
            pushBack(v);
            return true;
        }
        Node2* cur = nodeAt(index);
        Node2* node = new Node2(v);
        node->prev = cur->prev;
        node->next = cur;
        cur->prev->next = node;
        cur->prev = node;
        return true;
    }

    // Добавление перед первым элементом со значением value.
    bool insertBefore(int value, int v) {
        Node2* cur = head;
        while (cur != nullptr && cur->value != value) {
            cur = cur->next;
        }
        if (cur == nullptr) {
            return false;
        }
        if (cur == head) {
            pushFront(v);
            return true;
        }
        Node2* node = new Node2(v);
        node->prev = cur->prev;
        node->next = cur;
        cur->prev->next = node;
        cur->prev = node;
        return true;
    }

    // Добавление после первого элемента со значением value.
    bool insertAfter(int value, int v) {
        Node2* cur = head;
        while (cur != nullptr && cur->value != value) {
            cur = cur->next;
        }
        if (cur == nullptr) {
            return false;
        }
        if (cur == tail) {
            pushBack(v);
            return true;
        }
        Node2* node = new Node2(v);
        node->prev = cur;
        node->next = cur->next;
        cur->next->prev = node;
        cur->next = node;
        return true;
    }

    // Удаление элемента по индексу.
    bool eraseAt(int index) {
        int n = size();
        if (index < 0 || index >= n) {
            return false;
        }
        Node2* cur = nodeAt(index);
        if (cur->prev != nullptr) {
            cur->prev->next = cur->next;
        } else {
            head = cur->next;
        }
        if (cur->next != nullptr) {
            cur->next->prev = cur->prev;
        } else {
            tail = cur->prev;
        }
        delete cur;
        return true;
    }

    // Удаление k элементов, начиная с индекса index.
    int eraseK(int index, int k) {
        int n = size();
        if (index < 0 || index >= n || k <= 0) {
            return 0;
        }
        int removed = 0;
        while (removed < k && index < size() && eraseAt(index)) {
            ++removed;
        }
        return removed;
    }

    // Добавление k элементов из массива values, начиная с индекса index.
    int insertK(int index, int k, const int* values) {
        int n = size();
        if (index < 0 || index > n || k <= 0 || values == nullptr) {
            return 0;
        }
        for (int i = 0; i < k; ++i) {
            insertAt(index + i, values[i]);
        }
        return k;
    }

    // Сортировка очереди вставками: ascending = true — по возрастанию,
    // ascending = false — по убыванию.
    void sortInsertion(bool ascending = true) {
        if (head == nullptr || head->next == nullptr) {
            return;
        }
        Node2* sortedHead = nullptr;
        Node2* sortedTail = nullptr;
        Node2* cur = head;
        while (cur != nullptr) {
            Node2* next = cur->next;
            cur->prev = nullptr;
            cur->next = nullptr;
            if (sortedHead == nullptr) {
                sortedHead = sortedTail = cur;
            } else {
                Node2* pos = sortedHead;
                while (pos != nullptr &&
                       (ascending ? pos->value <= cur->value
                                  : pos->value >= cur->value)) {
                    pos = pos->next;
                }
                if (pos == nullptr) {
                    cur->prev = sortedTail;
                    sortedTail->next = cur;
                    sortedTail = cur;
                } else if (pos == sortedHead) {
                    cur->next = sortedHead;
                    sortedHead->prev = cur;
                    sortedHead = cur;
                } else {
                    cur->prev = pos->prev;
                    cur->next = pos;
                    pos->prev->next = cur;
                    pos->prev = cur;
                }
            }
            cur = next;
        }
        head = sortedHead;
        tail = sortedTail;
    }

    // Классические операции очереди: enqueue — в хвост, dequeue — из головы.
    void enqueue(int v) { pushBack(v); }
    bool dequeue() { return eraseAt(0); }

    string toString() const {
        if (head == nullptr) {
            return "(пустая)";
        }
        ostringstream out;
        for (Node2* cur = head; cur != nullptr; cur = cur->next) {
            if (cur != head) {
                out << ' ';
            }
            out << cur->value;
        }
        return out.str();
    }
};

// ============================================================================
//                     АВТОДЕМОНСТРАЦИЯ ВСЕХ ОПЕРАЦИЙ
// ============================================================================

template <typename T>
void demo(const char* title) {
    cout << "\n================ " << title << " ================\n";
    T q;
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    cout << "Создание: enqueue(10), enqueue(20), enqueue(30) (голова слева)\n";
    cout << "  " << q.toString() << "\n";

    auto step = [&q](const char* name, auto action) {
        string before = q.toString();
        action();
        cout << name << ": " << before << " -> " << q.toString() << "\n";
    };

    // Классические операции очереди: enqueue — в конец, dequeue — из начала.
    step("enqueue(40)", [&] { q.enqueue(40); });
    step("dequeue() (снять голову)", [&] { q.dequeue(); });

    // Пункт 2: добавление в начало, в конец и по индексу.
    step("pushFront(5) (в начало)", [&] { q.pushFront(5); });
    step("pushBack(45) (в конец)", [&] { q.pushBack(45); });
    step("insertAt(2, 15)", [&] { q.insertAt(2, 15); });

    // Пункт 3: добавление перед и после заданного элемента.
    step("insertBefore(30, 25)", [&] { q.insertBefore(30, 25); });
    step("insertAfter(30, 35)", [&] { q.insertAfter(30, 35); });

    // Проверка обработки ошибок.
    cout << "insertBefore(99, 1): "
         << (q.insertBefore(99, 1) ? "выполнено" : "элемент 99 не найден") << "\n";
    cout << "eraseAt(100): "
         << (q.eraseAt(100) ? "выполнено" : "неверный индекс") << "\n";

    // Пункт 4: удаление и добавление k элементов с заданного индекса.
    step("eraseAt(1)", [&] { q.eraseAt(1); });
    {
        string before = q.toString();
        int removed = q.eraseK(1, 3);
        cout << "eraseK(1, 3): " << before << " -> " << q.toString()
             << " (удалено " << removed << ")\n";
    }
    {
        string before = q.toString();
        int values[3] = {70, 60, 50};
        int added = q.insertK(1, 3, values);
        cout << "insertK(1, 3, {70, 60, 50}): " << before << " -> " << q.toString()
             << " (добавлено " << added << ")\n";
    }

    // Пункт 6: сортировка вставками в обоих направлениях.
    step("sortInsertion(по возрастанию)", [&] { q.sortInsertion(true); });
    step("sortInsertion(по убыванию)", [&] { q.sortInsertion(false); });

    // Пункт 7: удаление очереди (освобождение памяти).
    step("clear()", [&] { q.clear(); });
    cout << "size() после clear(): " << q.size() << "\n";
}

int main() {
    setlocale(LC_ALL, ".65001");
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    cout << "Лабораторная работа № 11. Вариант 11.\n";
    cout << "Абстрактный тип данных – очереди.\n";

    demo<SinglyQueue>("ОДНОНАПРАВЛЕННАЯ ОЧЕРЕДЬ");
    demo<DoublyQueue>("ДВУНАПРАВЛЕННАЯ ОЧЕРЕДЬ");

    cout << "\nВсе операции выполнены, память освобождена.\n";
    return 0;
}
