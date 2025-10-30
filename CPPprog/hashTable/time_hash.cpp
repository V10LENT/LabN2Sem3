#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

// ==================== ХЕШ-ТАБЛИЦА (открытая адресация) ====================
class OpenHashTable {
private:
    int capacity;
    int size;
    vector<string> table;

    int hashFunction(const string& key) const {
        unsigned long hash = 0;
        for (char c : key)
            hash = (hash * 31 + c) % capacity;
        return hash % capacity;
    }

public:
    OpenHashTable(int cap = 10) : capacity(cap), size(0) {
        table.resize(capacity, "");
    }

    void insert(const string& key) {
        int index = hashFunction(key);
        int start = index;
        do {
            if (table[index] == "" || table[index] == "DELETED") {
                table[index] = key;
                size++;
                return;
            }
            if (table[index] == key) return;
            index = (index + 1) % capacity;
        } while (index != start);
    }

    bool search(const string& key) const {
        int index = hashFunction(key);
        int start = index;
        do {
            if (table[index] == "") return false;
            if (table[index] == key) return true;
            index = (index + 1) % capacity;
        } while (index != start);
        return false;
    }

    double loadFactor() const {
        return static_cast<double>(size) / capacity;
    }
};

// ==================== ХЕШ-ТАБЛИЦА (цепочки) ====================
class ChainHashTable {
private:
    int capacity;
    int size;
    vector<list<string>> table;

    int hashFunction(const string& key) const {
        unsigned long hash = 0;
        for (char c : key)
            hash = (hash * 31 + c) % capacity;
        return hash % capacity;
    }

public:
    ChainHashTable(int cap = 10) : capacity(cap), size(0) {
        table.resize(capacity);
    }

    void insert(const string& key) {
        int index = hashFunction(key);
        for (const auto& k : table[index])
            if (k == key) return;
        table[index].push_back(key);
        size++;
    }

    bool search(const string& key) const {
        int index = hashFunction(key);
        for (const auto& k : table[index])
            if (k == key) return true;
        return false;
    }

    double loadFactor() const {
        return static_cast<double>(size) / capacity;
    }
};

// ==================== ЭМПИРИЧЕСКИЙ АНАЛИЗ ====================
string randomKey(int length = 6) {
    string s;
    for (int i = 0; i < length; ++i)
        s += 'a' + rand() % 26;
    return s;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand(static_cast<unsigned>(time(0)));

    int N = 10000;  // количество элементов
    int M = 5000;   // количество поисков
    int capacity = 15000;

    // Создаем две таблицы
    OpenHashTable openTable(capacity);
    ChainHashTable chainTable(capacity);

    vector<string> dataset;
    dataset.reserve(N);

    // Генерация случайных данных
    for (int i = 0; i < N; ++i) {
        string key = randomKey();
        dataset.push_back(key);
        openTable.insert(key);
        chainTable.insert(key);
    }

    // Подготовка запросов для поиска
    vector<string> queries;
    queries.reserve(M);
    for (int i = 0; i < M / 2; ++i)
        queries.push_back(dataset[rand() % N]); // существующие ключи
    for (int i = M / 2; i < M; ++i)
        queries.push_back(randomKey()); // несуществующие ключи

    // === Измерение времени для открытой адресации ===
    auto startOpen = chrono::high_resolution_clock::now();
    for (const auto& q : queries) openTable.search(q);
    auto endOpen = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> openTime = endOpen - startOpen;

    // === Измерение времени для метода цепочек ===
    auto startChain = chrono::high_resolution_clock::now();
    for (const auto& q : queries) chainTable.search(q);
    auto endChain = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> chainTime = endChain - startChain;

    // === Вывод результатов ===
    cout << "N = " << N << ", M = " << M << endl;
    cout << "-----------------------------------\n";

    cout << "Метод открытой адресации:\n";
    cout << "  Load Factor: " << openTable.loadFactor() << endl;
    cout << "  Время поиска: " << openTime.count() << " мс\n\n";

    cout << "Метод цепочек:\n";
    cout << "  Load Factor: " << chainTable.loadFactor() << endl;
    cout << "  Время поиска: " << chainTime.count() << " мс\n";

    cout << "-----------------------------------\n";

    return 0;
}
