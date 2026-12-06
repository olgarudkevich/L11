#include <iostream>
#include <list>
#include <iterator>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

void printList(const string& title, const list<int>& l) {
    cout << title;
    if (l.empty()) cout << "(список порожній)";
    for (int x : l) cout << x << " ";
    cout << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int n;
    cout << "Введіть кількість елементів N (N > 0): ";
    while (!(cin >> n) || n <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка! N має бути додатним цілим числом. Повторіть: ";
    }

    list<int> numbers;
    cout << "Введіть " << n << " цілих чисел: ";
    for (int i = 0; i < n; ++i) {
        int x;
        while (!(cin >> x)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка! Введіть ціле число: ";
        }
        numbers.push_back(x);
    }

    printList("\nПочатковий список:                   ", numbers);

    // 1) Вилучення всіх елементів, кратних 3
    int removed = 0;
    auto it = numbers.begin();
    while (it != numbers.end()) {
        if (*it % 3 == 0) {
            it = numbers.erase(it);
            ++removed;
        }
        else {
            ++it;
        }
    }
    printList("Після вилучення кратних 3:           ", numbers);
    cout << "  (вилучено елементів: " << removed << ")\n";

    // 2) Вставка 88 після кожної неперекривної пари однакових сусідніх елементів
    int inserted = 0;
    it = numbers.begin();
    while (it != numbers.end()) {
        auto nxt = next(it);
        if (nxt != numbers.end() && *it == *nxt) {
            numbers.insert(next(nxt), 88);
            ++inserted;
            it = next(nxt);
            ++it;
        }
        else {
            ++it;
        }
    }
    printList("Після вставки 88 після пар:          ", numbers);
    cout << "  (вставлено 88: " << inserted << ")\n";

    printList("\nРезультуючий список:                 ", numbers);
    return 0;
}
