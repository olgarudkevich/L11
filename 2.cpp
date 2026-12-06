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
