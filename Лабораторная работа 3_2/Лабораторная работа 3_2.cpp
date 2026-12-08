#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// Структура для хранения даты
struct Date {
    int day;
    int month;
    int year;
};

// Структура страхового полиса
struct Policy {
    string policyNumber;
    string owner;
    string agent;
    double payout;
    Date incidentDate;
};

// Вспомогательная структура для статистики по месяцам
struct MonthStat {
    string name;
    int count;
};

// Вспомогательная структура для статистики по агентам
struct AgentStat {
    string agent;
    int clients;
};

// ---------- Проверка корректности ввода ----------

// Ввод целого числа с повторением при ошибке типа
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "\nОшибка: введите целое число. Повторите ввод.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Ввод вещественного числа с повторением при ошибке типа
double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "\nОшибка: введите число. Повторите ввод.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Ввод непустой строки
string readNonEmptyString(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);

        bool onlySpaces = true;
        for (char c : s) {
            if (!isspace(static_cast<unsigned char>(c))) {
                onlySpaces = false;
                break;
            }
        }

        if (!onlySpaces) {
            return s;
        }

        cout << "\nОшибка: поле не может быть пустым. Повторите ввод.\n";
    }
}

// Проверка високосного года
bool isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

// Количество дней в месяце
int daysInMonth(int month, int year) {
    switch (month) {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        return 31;
    case 4: case 6: case 9: case 11:
        return 30;
    case 2:
        return isLeapYear(year) ? 29 : 28;
    default:
        return 0;
    }
}

// Проверка корректности даты
bool isValidDate(const Date& d) {
    if (d.year <= 0) return false;
    if (d.month < 1 || d.month > 12) return false;

    int maxDay = daysInMonth(d.month, d.year);
    return d.day >= 1 && d.day <= maxDay;
}

// Ввод даты с циклической проверкой
Date readDate(const string& prompt) {
    Date d;

    while (true) {
        cout << prompt << endl;

        d.day = readInt("  день: ");
        d.month = readInt("  месяц: ");
        d.year = readInt("  год: ");

        if (isValidDate(d)) {
            return d;
        }

        cout << "\nОшибка: некорректная дата. Повторите ввод.\n";
    }
}

// Сравнение дат: возвращает true, если a < b
bool dateLess(const Date& a, const Date& b) {
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    return a.day < b.day;
}

// Проверка попадания даты в период [start, end]
bool dateInRange(const Date& d, const Date& start, const Date& end) {
    return !dateLess(d, start) && !dateLess(end, d);
}

// Вывод даты в формате ДД.ММ.ГГГГ
void printDate(const Date& d) {
    cout << setfill('0') << setw(2) << d.day << "."
        << setw(2) << d.month << "."
        << setw(4) << d.year << setfill(' ');
}

// Ручной ввод одной записи с проверкой
void inputPolicy(Policy& p, int index) {
    cout << "\nЗапись " << index + 1 << endl;

    p.policyNumber = readNonEmptyString("Номер полиса: ");
    p.owner = readNonEmptyString("Владелец полиса: ");
    p.agent = readNonEmptyString("Страховой агент: ");

    while (true) {
        p.payout = readDouble("Сумма выплаты: ");
        if (p.payout >= 0) {
            break;
        }
        cout << "\nОшибка: сумма выплаты не может быть отрицательной. Повторите ввод.\n";
    }

    p.incidentDate = readDate("Дата страхового случая:");
}

int main() {
    setlocale(LC_ALL, "Russian");

    const int N = 5;

    // Динамический массив структур Policy
    Policy* policies = new Policy[N];

    int mode;

    // Циклическая проверка выбора режима
    while (true) {
        mode = readInt("Выберите способ ввода:\n1 — тестовые данные\n2 — ручной ввод\nВаш выбор: ");
        if (mode == 1 || mode == 2) {
            break;
        }
        cout << "\nОшибка: выберите 1 или 2. Повторите ввод.\n";
    }

    if (mode == 2) {
        for (int i = 0; i < N; i++) {
            inputPolicy(policies[i], i);
        }
    }
    else {
        // Тестовые данные
        policies[0] = { "P001", "Иванов И.И.", "Петров А.С.", 15000.0, {5, 5, 2025} };
        policies[1] = { "P002", "Петрова М.В.", "Петров А.С.", 12000.0, {15, 6, 2025} };
        policies[2] = { "P003", "Сидоров К.Н.", "Смирнова Е.В.", 8000.0, {20, 7, 2025} };
        policies[3] = { "P004", "Кузнецов Д.А.", "Смирнова Е.В.", 10000.0, {10, 9, 2025} };
        policies[4] = { "P005", "Орлова А.П.", "Иванов С.И.", 5000.0, {25, 8, 2025} };
    }

    // 1. Количество обратившихся и общая сумма выплат
    int count = N;
    double total = 0.0;

    for (int i = 0; i < N; i++) {
        total += policies[i].payout;
    }

    cout << "\nКоличество обратившихся в страховую компанию: " << count << endl;
    cout << fixed << setprecision(2);
    cout << "Общая сумма выплат по полисам: " << total << " руб." << endl;

    // 2. Список владельцев за заданный период
    Date startDate = readDate("\nВведите начало периода:");

    Date endDate;
    while (true) {
        endDate = readDate("Введите конец периода:");

        if (!dateLess(endDate, startDate)) {
            break;
        }

        cout << "\nОшибка: конец периода не может быть раньше начала. Повторите ввод конца периода.\n";
    }

    cout << "\nВладельцы, обратившиеся в период с ";
    printDate(startDate);
    cout << " по ";
    printDate(endDate);
    cout << ":" << endl;

    bool found = false;
    for (int i = 0; i < N; i++) {
        if (dateInRange(policies[i].incidentDate, startDate, endDate)) {
            found = true;
            cout << "- " << policies[i].owner
                << ", полис " << policies[i].policyNumber
                << ", дата: ";
            printDate(policies[i].incidentDate);
            cout << ", выплата: " << policies[i].payout << " руб." << endl;
        }
    }

    if (!found) {
        cout << "В заданный период обращений нет." << endl;
    }

    // 3. Статистика по месяцам с апреля по сентябрь
    MonthStat* monthStats = new MonthStat[6]{
        {"Апрель", 0},
        {"Май", 0},
        {"Июнь", 0},
        {"Июль", 0},
        {"Август", 0},
        {"Сентябрь", 0}
    };

    for (int i = 0; i < N; i++) {
        int m = policies[i].incidentDate.month;
        if (m >= 4 && m <= 9) {
            monthStats[m - 4].count++;
        }
    }

    cout << "\nСтатистика по месяцам (апрель — сентябрь):" << endl;
    for (int i = 0; i < 6; i++) {
        cout << monthStats[i].name << ": " << monthStats[i].count << endl;
    }

    // 4. Поиск агента с наибольшим количеством клиентов
    AgentStat* agentStats = new AgentStat[N];
    int agentCount = 0;

    // Формируем список уникальных агентов
    for (int i = 0; i < N; i++) {
        int pos = -1;
        for (int j = 0; j < agentCount; j++) {
            if (agentStats[j].agent == policies[i].agent) {
                pos = j;
                break;
            }
        }

        if (pos == -1) {
            agentStats[agentCount].agent = policies[i].agent;
            agentStats[agentCount].clients = 0;
            agentCount++;
        }
    }

    // Для каждого агента считаем уникальных клиентов
    for (int j = 0; j < agentCount; j++) {
        string* owners = new string[N];
        int ownerCount = 0;

        for (int i = 0; i < N; i++) {
            if (policies[i].agent == agentStats[j].agent) {
                bool seen = false;

                for (int k = 0; k < ownerCount; k++) {
                    if (owners[k] == policies[i].owner) {
                        seen = true;
                        break;
                    }
                }

                if (!seen) {
                    owners[ownerCount] = policies[i].owner;
                    ownerCount++;
                }
            }
        }

        agentStats[j].clients = ownerCount;
        delete[] owners;
    }

    int maxClients = 0;
    for (int j = 0; j < agentCount; j++) {
        if (agentStats[j].clients > maxClients) {
            maxClients = agentStats[j].clients;
        }
    }

    cout << "\nНаибольшее количество клиентов у агента(ов): " << maxClients << endl;

    for (int j = 0; j < agentCount; j++) {
        if (agentStats[j].clients == maxClients) {
            cout << "- " << agentStats[j].agent
                << " (клиентов: " << agentStats[j].clients << ")" << endl;
        }
    }

    // Освобождение динамической памяти
    delete[] policies;
    delete[] monthStats;
    delete[] agentStats;

    return 0;
}