#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <locale>
#include <windows.h>

// ============================================================
//  Обобщённый контейнерный класс (шаблон) для хранения данных
// ============================================================
template <typename T>
class Container {
private:
    std::vector<T> data;
public:
    void add(const T& item) { data.push_back(item); }
    void clear() { data.clear(); }
    size_t size() const { return data.size(); }
    bool  empty() const { return data.empty(); }

    T& operator[](size_t i) { return data[i]; }
    const T& operator[](size_t i) const { return data[i]; }

    std::vector<T>& getVector() { return data; }
    const std::vector<T>& getVector() const { return data; }

    typename std::vector<T>::iterator       begin() { return data.begin(); }
    typename std::vector<T>::iterator       end() { return data.end(); }
    typename std::vector<T>::const_iterator begin() const { return data.begin(); }
    typename std::vector<T>::const_iterator end()   const { return data.end(); }
};

// ============================================================
//  Структура «Поезд»
// ============================================================
struct Train {
    std::string number;         // номер поезда
    std::string destination;    // станция назначения
    std::string departureTime;  // время отправления "ЧЧ:ММ"
};

// Структура для группировки поездов по станциям назначения
struct DestinationGroup {
    std::string       station;
    Container<Train>  trains;
};

// ============================================================
//  Вспомогательные функции
// ============================================================
std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool isValidTime(const std::string& time) {
    if (time.size() != 5 || time[2] != ':') return false;
    for (int i : {0, 1, 3, 4})
        if (!isdigit((unsigned char)time[i])) return false;
    int h = (time[0] - '0') * 10 + (time[1] - '0');
    int m = (time[3] - '0') * 10 + (time[4] - '0');
    return h >= 0 && h <= 23 && m >= 0 && m <= 59;
}

void printHeader() {
    std::cout << std::left
        << std::setw(12) << "Номер"
        << std::setw(28) << "Станция назначения"
        << std::setw(12) << "Отправление" << "\n";
    std::cout << std::string(52, '-') << "\n";
}

void printTrain(const Train& t) {
    std::cout << std::left
        << std::setw(12) << t.number
        << std::setw(40) << t.destination
        << std::setw(12) << t.departureTime << "\n";
}

// ============================================================
//  Операции с данными
// ============================================================

// 1) Ввод данных с клавиатуры
Train inputTrainFromKeyboard() {
    Train t;
    std::cout << "Номер поезда: ";
    std::getline(std::cin, t.number);
    t.number = trim(t.number);

    std::cout << "Станция назначения: ";
    std::getline(std::cin, t.destination);
    t.destination = trim(t.destination);

    while (true) {
        std::cout << "Время отправления (ЧЧ:ММ): ";
        std::getline(std::cin, t.departureTime);
        t.departureTime = trim(t.departureTime);
        if (isValidTime(t.departureTime)) break;
        std::cout << "  Ошибка: неверный формат времени. Попробуйте снова.\n";
    }
    return t;
}

// 2) Загрузка данных из файла
//    Формат строки: номер;станция;ЧЧ:ММ
void loadFromFile(Container<Train>& trains) {
    std::cout << "Введите имя файла: ";
    std::string filename;
    std::getline(std::cin, filename);
    filename = trim(filename);

    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cout << "Не удалось открыть файл \"" << filename << "\".\n";
        return;
    }

    int loaded = 0, skipped = 0;
    std::string line;
    while (std::getline(fin, line)) {
        if (trim(line).empty()) continue;

        size_t p1 = line.find(';');
        size_t p2 = (p1 == std::string::npos) ? std::string::npos
            : line.find(';', p1 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos) {
            ++skipped; continue;
        }
        Train t;
        t.number = trim(line.substr(0, p1));
        t.destination = trim(line.substr(p1 + 1, p2 - p1 - 1));
        t.departureTime = trim(line.substr(p2 + 1));

        if (t.number.empty() || t.destination.empty() || !isValidTime(t.departureTime)) {
            ++skipped; continue;
        }
        trains.add(t);
        ++loaded;
    }
    fin.close();
    std::cout << "Загружено записей: " << loaded
        << ". Пропущено: " << skipped << ".\n";
}

// 3) Вывод всех поездов
void printAllTrains(const Container<Train>& trains) {
    if (trains.empty()) {
        std::cout << "Список поездов пуст.\n";
        return;
    }
    printHeader();
    for (const auto& t : trains) printTrain(t);
}

// 4) Поиск по номеру поезда
void findTrainByNumber(const Container<Train>& trains) {
    std::cout << "Введите номер поезда: ";
    std::string num;
    std::getline(std::cin, num);
    num = trim(num);

    bool found = false;
    for (const auto& t : trains) {
        if (t.number == num) {
            if (!found) printHeader();
            printTrain(t);
            found = true;
        }
    }
    if (!found) std::cout << "Поезд с номером \"" << num << "\" не найден.\n";
}

// 5) Поиск по станции назначения
void findTrainsByDestination(const Container<Train>& trains) {
    std::cout << "Введите станцию назначения: ";
    std::string dest;
    std::getline(std::cin, dest);
    dest = trim(dest);

    bool found = false;
    for (const auto& t : trains) {
        if (t.destination == dest) {
            if (!found) printHeader();
            printTrain(t);
            found = true;
        }
    }
    if (!found) std::cout << "Поездов до станции \"" << dest << "\" нет.\n";
}

// 6) Обобщённый список станций назначения
void showDestinations(const Container<Train>& trains) {
    Container<std::string> stations;
    for (const auto& t : trains) {
        bool exists = false;
        for (const auto& s : stations) if (s == t.destination) { exists = true; break; }
        if (!exists) stations.add(t.destination);
    }
    if (stations.empty()) { std::cout << "Список станций пуст.\n"; return; }

    std::cout << "Станции назначения (" << stations.size() << "):\n";
    for (const auto& s : stations) std::cout << "  - " << s << "\n";
}

// 7) Обобщённый список времён отправления
void showDepartureTimes(const Container<Train>& trains) {
    Container<std::string> times;
    for (const auto& t : trains) {
        bool exists = false;
        for (const auto& s : times) if (s == t.departureTime) { exists = true; break; }
        if (!exists) times.add(t.departureTime);
    }
    if (times.empty()) { std::cout << "Список времён отправления пуст.\n"; return; }

    std::sort(times.getVector().begin(), times.getVector().end());
    std::cout << "Времена отправления (" << times.size() << "):\n";
    for (const auto& s : times) std::cout << "  - " << s << "\n";
}

// 8) Поезда, сгруппированные по станциям назначения
void showGroupedByDestination(const Container<Train>& trains) {
    if (trains.empty()) { std::cout << "Список поездов пуст.\n"; return; }

    Container<DestinationGroup> groups;
    for (const auto& t : trains) {
        bool found = false;
        for (auto& g : groups.getVector()) {
            if (g.station == t.destination) { g.trains.add(t); found = true; break; }
        }
        if (!found) {
            DestinationGroup g;
            g.station = t.destination;
            g.trains.add(t);
            groups.add(g);
        }
    }

    for (const auto& g : groups) {
        std::cout << "\n>> Станция: " << g.station
            << " (поездов: " << g.trains.size() << ")\n";
        std::cout << "   " << std::left
            << std::setw(12) << "Номер"
            << std::setw(12) << "Отправление" << "\n";
        std::cout << "   " << std::string(24, '-') << "\n";
        for (const auto& t : g.trains) {
            std::cout << "   " << std::left
                << std::setw(12) << t.number
                << std::setw(12) << t.departureTime << "\n";
        }
    }
}

// ============================================================
//  Меню
// ============================================================
void showMenu() {
    std::cout << "\n========== МЕНЮ ==========\n";
    std::cout << " 1. Ввод данных с клавиатуры\n";
    std::cout << " 2. Загрузка данных из файла\n";
    std::cout << " 3. Вывод всех поездов\n";
    std::cout << " 4. Поиск по номеру поезда\n";
    std::cout << " 5. Поиск по станции назначения\n";
    std::cout << " 6. Список станций назначения\n";
    std::cout << " 7. Список времён отправления\n";
    std::cout << " 8. Поезда, сгруппированные по станциям\n";
    std::cout << " 0. Выход\n";
    std::cout << "==========================\n";
    std::cout << "Ваш выбор: ";
}

// ============================================================
//  Главная функция
// ============================================================
int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Container<Train> trains;   // основной контейнер с данными

    while (true) {
        showMenu();

        std::string line;
        std::getline(std::cin, line);

        int choice = -1;
        try { choice = std::stoi(line); }
        catch (...) { choice = -1; }

        switch (choice) {
        case 1: {
            Train t = inputTrainFromKeyboard();
            trains.add(t);
            std::cout << "Поезд добавлен.\n";
            break;
        }
        case 2: loadFromFile(trains);            break;
        case 3: printAllTrains(trains);          break;
        case 4: findTrainByNumber(trains);       break;
        case 5: findTrainsByDestination(trains); break;
        case 6: showDestinations(trains);        break;
        case 7: showDepartureTimes(trains);      break;
        case 8: showGroupedByDestination(trains);break;
        case 0:
            std::cout << "Выход из программы.\n";
            return 0;
        default:
            std::cout << "Неверный пункт меню.\n";
        }
    }
}