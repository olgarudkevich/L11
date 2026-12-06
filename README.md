# L11
# Завдання 1
# Хід роботи (Завдання 1, варіант 12)
1.	Налаштувати кодування консолі (UTF-8) і ввести кількість елементів $N$ з перевіркою, щоб значення було додатним цілим числом. 
2.	Заповнити двозв'язний список std::list<int> цілими числами з клавіатури та вивести початковий список. 
3.	Пройти список ітератором і видалити всі елементи, кратні 3 (*it % 3 == 0), через erase(it) із підрахунком видалених елементів та вивести проміжний результат. 
4.	Пройти оновлений список і після кожної неперекривної пари сусідніх однакових елементів (*it == *nxt) вставити 88 через insert(next(nxt), 88), переходячи далі за пару та вставлене число, щоб пари не перекривалися. 
5.	Вивести проміжний стан після вставки та підсумковий результуючий список. 
## Код
```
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
```
<img width="974" height="425" alt="image" src="https://github.com/user-attachments/assets/6c5be6bc-b88e-4874-b691-87e55aa27149" />


# Завдання 2
# Хід роботи (Завдання 2, варіант 12)
Описати структуру Train із полями номера поїзда, станції відправлення, станції прибуття та кількості вільних місць, а також функції для табличного виведення з урахуванням UTF-8
Створити двозв'язний список std::list<Train>, заповнити його початковими записами (не менше 5) і вивести на екран
Додати один запис на початок списку за допомогою push_front та один у кінець за допомогою push_back, після чого вивести оновлений список
Відібрати й вивести поїзди, у яких кількість вільних місць більша за 10
Видалити зі списку поїзди без вільних місць (freeSeats == 0) за допомогою remove_if та вивести результат
Відсортувати список за номером поїзда за зростанням методом sort і вивести фінальний список 
## Код
```
#include <iostream>
#include <list>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct Train {
    int number;
    string departure;
    string arrival;
    int freeSeats;
};

// кількість символів у UTF-8 рядку (для рівного вирівнювання кирилиці)
size_t utf8Len(const string& s) {
    size_t n = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) ++n;
    return n;
}

string pad(const string& s, size_t w) {
    size_t l = utf8Len(s);
    return l >= w ? s : s + string(w - l, ' ');
}

void printTrains(const list<Train>& trains) {
    cout << pad("Номер", 10) << pad("Відправлення", 22) << pad("Прибуття", 22) << "Вільні місця\n";
    cout << string(68, '-') << "\n";
    if (trains.empty()) {
        cout << "(список порожній)\n";
        return;
    }
    for (const Train& t : trains) {
        cout << pad(to_string(t.number), 10)
             << pad(t.departure, 22)
             << pad(t.arrival, 22)
             << t.freeSeats << "\n";
    }
}

bool hasNoFreeSeats(const Train& t) {
    return t.freeSeats == 0;
}

bool compareByNumber(const Train& a, const Train& b) {
    return a.number < b.number;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    list<Train> trains = {
        {715, "Київ",         "Львів",        24},
        {105, "Київ",         "Одеса",         0},
        {43,  "Харків",       "Івано-Франківськ", 15},
        {86,  "Львів",        "Запоріжжя",     6},
        {12,  "Львів",        "Одеса",         0},
        {749, "Київ",         "Ужгород",      32}
    };

    cout << "1) Початковий список поїздів:\n";
    printTrains(trains);

    trains.push_front({138, "Хмельницький", "Київ", 19});
    trains.push_back({55, "Київ", "Рахів", 8});
    cout << "\n2) Після додавання запису на початок і в кінець:\n";
    printTrains(trains);

    cout << "\n3) Поїзди, де понад 10 вільних місць:\n";
    list<Train> filtered;
    for (const Train& t : trains) {
        if (t.freeSeats > 10) {
            filtered.push_back(t);
        }
    }
    printTrains(filtered);

    trains.remove_if(hasNoFreeSeats);
    cout << "\n4) Після видалення поїздів без вільних місць:\n";
    printTrains(trains);

    trains.sort(compareByNumber);
    cout << "\n5) Після сортування за номером (зростання):\n";
    printTrains(trains);

    return 0;
}
```
<img width="974" height="442" alt="image" src="https://github.com/user-attachments/assets/7b294692-6b4b-4234-824d-9a1445a45fea" />

 # Висновок 
Під час виконання лабораторної роботи № 11 для 12-го варіанта реалізовано роботу з двозв'язним списком std::list<int> та ітераторами (вилучення чисел, кратних 3, і вставку 88 після кожної неперекривної пари однакових сусідніх елементів), а також керування списком структур Train (push_front, push_back, відбір рейсів із понад 10 вільними місцями, видалення записів без вільних місць через remove_if та сортування за номером за зростанням методом sort) із відображенням проміжних і підсумкових даних.
